#include <gui/SceneParser.h>

#include <core/Factory.h>
#include <core/Node.h>

#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

namespace {

struct Element {
    std::string name;
    bool openedNode;
};

class Parser {
public:
    Parser(const std::string& text, std::string& error)
        : m_text(text), m_pos(0), m_error(error), m_root(NULL) {}

    bool parse(Node*& root) {
        std::vector<Node*> nodes;
        std::vector<Element> elements;

        while (skipUntilTag()) {
            if (consume("<!--")) {
                if (!skipThrough("-->", "unterminated XML comment")) return false;
                continue;
            }
            if (consume("<?")) {
                if (!skipThrough("?>", "unterminated XML declaration")) return false;
                continue;
            }
            if (consume("<!")) {
                if (!skipThrough(">", "unterminated XML directive")) return false;
                continue;
            }
            if (consume("</")) {
                const std::string name = readName();
                skipWhitespace();
                if (!consume(">")) return fail("expected '>' after closing tag");
                if (elements.empty())
                    return fail("unexpected closing tag </" + name + ">");
                if (elements.back().name != name)
                    return fail("expected closing tag </" + elements.back().name +
                                "> but found </" + name + ">");
                if (elements.back().openedNode) nodes.pop_back();
                elements.pop_back();
                continue;
            }
            if (!consume("<")) return fail("expected '<'");

            const std::string name = readName();
            if (name.empty()) return fail("missing element name");

            std::map<std::string, std::string> attributes;
            bool selfClosing = false;
            if (!readAttributes(attributes, selfClosing)) return false;

            Node* openedNode = NULL;
            if (!m_root) {
                if (name != "Node") return fail("the root element must be <Node>");
                m_root = new Node();
                applyAttributes(m_root, attributes);
                nodes.push_back(m_root);
                openedNode = m_root;
            } else {
                if (nodes.empty()) return fail("element outside the root node");
                BaseObject* object = Factory::getInstance(name.c_str());
                if (!object) {
                    // Keep the historical scene-reader behaviour: unsupported
                    // SOFA components are reported but do not make the whole
                    // scene unreadable. This is useful for teaching scenes that
                    // still contain collision components absent from microSOFA.
                    std::cerr << "[scene warning] Component <" << name
                              << "> is not available in microSOFA and was skipped ("
                              << location() << ").\n"
                              << "  Hint: remove it only from a working copy if the scene does not "
                              << "depend on that component." << std::endl;
                } else {
                    applyAttributes(object, attributes);
                    nodes.back()->attach(object);
                    openedNode = dynamic_cast<Node*>(object);
                    if (openedNode) nodes.push_back(openedNode);
                }
            }

            if (selfClosing) {
                if (openedNode) nodes.pop_back();
            } else {
                elements.push_back(Element{name, openedNode != NULL});
            }
        }

        if (!elements.empty()) return fail("unclosed element <" + elements.back().name + ">");
        if (!m_root) return fail("empty scene");
        root = m_root;
        return true;
    }

private:
    bool skipUntilTag() {
        while (m_pos < m_text.size() && m_text[m_pos] != '<') ++m_pos;
        return m_pos < m_text.size();
    }

    bool consume(const char* token) {
        const std::string value(token);
        if (m_text.compare(m_pos, value.size(), value) != 0) return false;
        m_pos += value.size();
        return true;
    }

    bool skipThrough(const char* token, const char* message) {
        const std::string value(token);
        const std::size_t end = m_text.find(value, m_pos);
        if (end == std::string::npos) return fail(message);
        m_pos = end + value.size();
        return true;
    }

    void skipWhitespace() {
        while (m_pos < m_text.size() &&
               std::isspace(static_cast<unsigned char>(m_text[m_pos])))
            ++m_pos;
    }

    std::string readName() {
        const std::size_t begin = m_pos;
        while (m_pos < m_text.size()) {
            const unsigned char c = static_cast<unsigned char>(m_text[m_pos]);
            if (!(std::isalnum(c) || c == '_' || c == '-' || c == ':' || c == '.'))
                break;
            ++m_pos;
        }
        return m_text.substr(begin, m_pos - begin);
    }

    bool readAttributes(std::map<std::string, std::string>& attributes,
                        bool& selfClosing) {
        while (m_pos < m_text.size()) {
            skipWhitespace();
            if (consume("/>")) {
                selfClosing = true;
                return true;
            }
            if (consume(">")) return true;

            const std::string name = readName();
            if (name.empty()) return fail("invalid attribute name");
            skipWhitespace();
            if (!consume("=")) return fail("expected '=' after attribute " + name);
            skipWhitespace();
            if (m_pos >= m_text.size() ||
                (m_text[m_pos] != '\"' && m_text[m_pos] != '\''))
                return fail("expected quoted value for attribute " + name);
            const char quote = m_text[m_pos++];
            const std::size_t begin = m_pos;
            const std::size_t end = m_text.find(quote, begin);
            if (end == std::string::npos)
                return fail("unterminated value for attribute " + name);
            attributes[name] = decodeEntities(m_text.substr(begin, end - begin));
            m_pos = end + 1;
        }
        return fail("unterminated start tag");
    }

    std::string decodeEntities(const std::string& value) {
        std::string result;
        for (std::size_t i = 0; i < value.size(); ++i) {
            if (value[i] != '&') {
                result += value[i];
                continue;
            }
            const std::size_t end = value.find(';', i + 1);
            if (end == std::string::npos) {
                result += value[i];
                continue;
            }
            const std::string entity = value.substr(i, end - i + 1);
            if (entity == "&amp;") result += '&';
            else if (entity == "&lt;") result += '<';
            else if (entity == "&gt;") result += '>';
            else if (entity == "&quot;") result += '\"';
            else if (entity == "&apos;") result += '\'';
            else result += entity;
            i = end;
        }
        return result;
    }

    void applyAttributes(BaseObject* object,
                         const std::map<std::string, std::string>& attributes) {
        for (std::map<std::string, std::string>::const_iterator it = attributes.begin();
             it != attributes.end(); ++it)
            object->setAttribute(it->first.c_str(), it->second.c_str());
    }

    bool fail(const std::string& message) {
        m_error = message + " at " + location();
        return false;
    }

    std::string location() const {
        std::size_t line = 1;
        std::size_t column = 1;
        for (std::size_t i = 0; i < m_pos && i < m_text.size(); ++i) {
            if (m_text[i] == '\n') {
                ++line;
                column = 1;
            } else {
                ++column;
            }
        }
        std::ostringstream out;
        out << "line " << line << ", column " << column;
        return out.str();
    }

    const std::string& m_text;
    std::size_t m_pos;
    std::string& m_error;
    Node* m_root;
};

}

namespace SceneParser {

bool readFile(const std::string& filename, Node*& root, std::string& error) {
    root = NULL;
    std::ifstream input(filename.c_str(), std::ios::in | std::ios::binary);
    if (!input) {
        error = "file does not exist or cannot be opened";
        return false;
    }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    const std::string text = buffer.str();
    Parser parser(text, error);
    return parser.parse(root);
}

}
