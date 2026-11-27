#include <core/Factory.h>
#include <core/Node.h>
#include <stdio.h>
#include <core/Visitor.h>
#include <core/BaseObject.h>
#include <state/State.h>
#include <topology/Topology.h>

Node::Node()
: d_dt("dt",0.001,this)
, d_gravity("gravity",TVec3(0,-1,0),this)
, d_tags("tags",std::string(),this)
{
    this->m_context = this;

    m_state = NULL;

    m_topology = NULL;
}

void Node::init() {
    for (unsigned i=0;i<m_childs.size();i++) {
        m_childs[i]->init();
    }
}

void Node::computeBBox(BoundingBox & min_bbox) {
    for (unsigned i=0;i<m_childs.size();i++) {
        m_childs[i]->computeBBox(min_bbox);
    }
}

State * Node::getMstate() {
    if (m_state) return m_state;
    Context* parent = getParent();
    return parent && parent != this ? parent->getMstate() : NULL;
}

Topology * Node::getTopology() {
    if (m_topology) return m_topology;
    Context* parent = getParent();
    return parent && parent != this ? parent->getTopology() : NULL;
}

void Node::draw(DisplayFlag flag) {
    for (unsigned i=0;i<m_childs.size();i++) {
        m_childs[i]->draw(flag);
    }
}

void Node::processVisitor(Visitor & v) {
    for (unsigned i=0;i<m_childs.size();i++) {
        if (dynamic_cast<Node * >(m_childs[i])) {
            Node * n = (Node *) m_childs[i];

            if (v.m_processChilds) n->processVisitor(v);
        }

        if (! v.processObject(m_childs[i])) return;
    }
}

Context * Node::getChild(std::string name) {
    if (name=="..") return this->getParent();
    if (name==".") return this;

    for (unsigned i=0;i<m_childs.size();i++) {
        if (m_childs[i]->getName() == name) return m_childs[i]->getContext();
    }

    return NULL;
}

Context * Node::getContext() {
    return this;
}

Context *  Node::getParent() {
    return this->m_context;
}

void Node::attach(BaseObject * o) {
    m_childs.push_back(o);
    o->setContext(this);

    if ((m_state == NULL) && (dynamic_cast<State*>(o))) m_state = (State*)o;
    if ((m_topology == NULL) && (dynamic_cast<Topology*>(o))) m_topology = (Topology*)o;
}

void Node::detach(BaseObject * o) {
    for (unsigned i=0;i<m_childs.size();i++) {
        if (m_childs[i] == o) {
            m_childs.erase(m_childs.begin()+i);

            if (o == (BaseObject*) m_state) m_state = NULL;
            if (o == (BaseObject*) m_topology) m_topology = NULL;

            o->setContext(NULL);
            return;
        }
    }
}

BaseObject * Node::getObject(std::string name) {
    if (name=="..") return this->getParent()->getObject(".");
    if (name==".") return this;

    for (unsigned i=0;i<m_childs.size();i++) {
        if (m_childs[i]->getName() == name) return m_childs[i];
    }

    return NULL;
}

TVec3 Node::getGravity() {
    return d_gravity.getValue();
}

double Node::getDt() {
    return d_dt.getValue();
}

BaseObject * Node::get(std::string link) {
    if (!link.empty() && link[0] == '@') link.erase(0, 1);

    // SOFA links may target a Data ("component.position"). microSOFA links
    // resolve the owning component; the caller selects the required field.
    const std::string::size_type slash = link.find_last_of("/\\");
    const std::string::size_type dot = link.find_last_of('.');
    if (dot != std::string::npos &&
        (slash == std::string::npos || dot > slash) &&
        link.substr(dot) != "." && link.substr(dot) != "..") {
        link.erase(dot);
    }

    Context * context = this;
    std::string name;

    std::string::size_type pos = link.find_last_of("/\\");

    if (pos == std::string::npos) {
        name = link;
    } else {
        name = link.substr(pos+1,link.length());

        std::string path = link.substr(0,pos);
        std::stringstream ss;
        ss.str(path);
        std::string item;

        while (std::getline(ss, item, '/')) {
            Context * c = context->getChild(item);
            if (c == NULL) break;
            context = c;
        }

    }

    return context->getObject(name);
}

std::string Node::getName() {
    return BaseObject::getName();
}

DECLARE_CLASS(Node)
