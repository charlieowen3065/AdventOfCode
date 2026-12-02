#include "../includes.h"

class Vector
{
public:

    Vector() {}

    Vector(double x,
           double y = 0.0,
           double z = 0.0)
        :
        _x(x),
        _y(y),
        _z(z)
    {}

    double x() { return _x; }
    double y() { return _y; }
    double z() { return _z; }

    double
    length()
    {
        return std::sqrt(std::pow(_x, 2) + std::pow(_y, 2) + std::pow(_z, 2));
    }

    void
    scale(double s)
    {
        _x *= s;
        _y *= s;
        _z *= s;
    }

    Vector
    unit_vector()
    {
        double L = this->length();
        return Vector(
            this->x() / L,
            this->y() / L,
            this->z() / L
        );
    }

protected:

    double _x;
    double _y;
    double _z;

};