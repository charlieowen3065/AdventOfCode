#include "../includes.h"
#include "vector.h"

class Point
{
public:
    Point(double x,
          double y = 0.0,
          double z = 0.0,
          int index = 0)
        :
        _x(x),
        _y(y),
        _z(z),
        _index(index)
    {}

    double x() { return _x; }
    double y() { return _y; }
    double z() { return _z; }
    int index() { return _index; }


    bool operator==(Point& other) const
    {
        return (
               (this->_x == other.x())
            && (this->_y == other.y())
            && (this->_z == other.z())
        );
    }


    double
    distance_from_origin()
    {
        return std::sqrt(
            std::pow(this->x(), 2) +
            std::pow(this->y(), 2) +
            std::pow(this->z(), 2)
        );
    }

    double
    distance_from_point(Point other_point)
    {
        return std::sqrt(
            std::pow(this->x() - other_point.x(), 2) +
            std::pow(this->y() - other_point.y(), 2) +
            std::pow(this->z() - other_point.z(), 2)
        );
    }

    void
    translate(Vector vector)
    {
        _x += vector.x();
        _y += vector.y();
        _z += vector.z();
    }

    Vector
    get_vector_to_point(Point to_point)
    {
        double vec_x = to_point.x() - this->x();
        double vec_y = to_point.y() - this->y();
        double vec_z = to_point.z() - this->z();
        return Vector(vec_x, vec_y, vec_z);
    }

    Vector
    get_vector_from_point(Point from_point)
    {
        double vec_x = this->x() - from_point.x();
        double vec_y = this->y() - from_point.y();
        double vec_z = this->z() - from_point.z();
        return Vector(vec_x, vec_y, vec_z);
    }

    Point
    get_translated_point(Vector vector)
    {
        return Point(
            this->x() + vector.x(),
            this->y() + vector.y(),
            this->z() + vector.z()
        );
    }

protected:

    double _x;
    double _y;
    double _z;
    int _index;

};