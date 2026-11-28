#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <Sofa/Vec.h>
#include <Sofa/Mat.h>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

typedef double TReal;
typedef sofa::defaulttype::Vec<3,TReal> TVec3;
typedef sofa::defaulttype::Vec<4,TReal> TVec4;
typedef sofa::defaulttype::Vec<6,TReal> TVec6;
typedef sofa::defaulttype::Vec<12,TReal> TVec12;
typedef sofa::defaulttype::Mat<3,3,TReal> TMat3x3;
typedef sofa::defaulttype::Mat<4,4,TReal> TMat4x4;
typedef sofa::defaulttype::Mat<6,6,TReal> TMat6x6;
typedef sofa::defaulttype::Mat<12,6,TReal> TMat12x6;
typedef sofa::defaulttype::Mat<6,12,TReal> TMat6x12;
typedef sofa::defaulttype::Mat<12,12,TReal> TMat12x12;

typedef sofa::defaulttype::Vec<2, unsigned int> TLine;
typedef sofa::defaulttype::Vec<3, unsigned int> TTriangle;
typedef sofa::defaulttype::Vec<4, unsigned int> TTetra;

typedef sofa::defaulttype::Vec<2,TReal> TTexCoord;
typedef sofa::defaulttype::Vec<4,TReal> TColor;

// Small dense square matrix used only for teaching and diagnostics. Production
// solves remain matrix-free; this representation makes element globalisation
// visible on tiny meshes.
class DenseMatrix {
public:
    DenseMatrix() : m_size(0) {}

    void resize(unsigned size) {
        m_size = size;
        m_values.assign(size * size, TReal(0));
    }

    void clear() {
        std::fill(m_values.begin(), m_values.end(), TReal(0));
    }

    unsigned size() const { return m_size; }

    void add(unsigned row, unsigned column, TReal value) {
        m_values[row * m_size + column] += value;
    }

    TReal & operator()(unsigned row, unsigned column) {
        return m_values[row * m_size + column];
    }

    const TReal & operator()(unsigned row, unsigned column) const {
        return m_values[row * m_size + column];
    }

private:
    unsigned m_size;
    std::vector<TReal> m_values;
};

extern std::string getFullPath(const char * fn);

struct BoundingBox
{
    TVec3 min;
    TVec3 max;

    BoundingBox()
        : min(std::numeric_limits<TReal>::max(),
              std::numeric_limits<TReal>::max(),
              std::numeric_limits<TReal>::max())
        , max(std::numeric_limits<TReal>::lowest(),
              std::numeric_limits<TReal>::lowest(),
              std::numeric_limits<TReal>::lowest()) {}
};

typedef struct DisplayFlag_s {
    enum  DisplayMode {
        STATS,
        VISUAL,
        STATE,
        FORCEFIELD,
        MAPPING,
        WIREFRAME,
        Nflag
    };

    bool isActive(DisplayMode m) {
        return flag & (1<<m);
    }

    void switchMode(DisplayMode mode) {
        if (isActive(mode)) flag &= ~(1<<mode);
        else flag |= (1<<mode);
    }

    int flag;
} DisplayFlag;

typedef struct {
    enum VecID_d {
        restPosition,
        position,
        velocity,
        force,
        vec_x,
        vec_q,
        vec_d,
        vec_r,
        NVecID
    };

} VecID;

typedef VecID::VecID_d TVecId;

typedef struct MechanicalParams_s {
    double mfactor;
    double bfactor;
    double kfactor;

    MechanicalParams_s() : mfactor(0), bfactor(0), kfactor(0) {}

    MechanicalParams_s(double m, double d, double s) {
        mfactor = m;
        bfactor = d;
        kfactor = s;
    }

} MechanicalParams;

#endif
