#include <mapping/IdentityMapping.h>

void IdentityMapping::init() {
    Mapping::init();
    if (!m_stateFrom || !m_stateTo) return;
    const std::vector<TVec3>& source = m_stateFrom->get(VecID::position);
    if (m_stateTo->size() == 0)
        for (unsigned i = 0; i < source.size(); ++i) m_stateTo->addPoint(source[i]);
    apply();
}

void IdentityMapping::apply() {
    if (!m_stateFrom || !m_stateTo) return;
    m_stateTo->get(VecID::position) = m_stateFrom->get(VecID::position);
}

DECLARE_CLASS(IdentityMapping)
