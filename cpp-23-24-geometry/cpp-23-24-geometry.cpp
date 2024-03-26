#include "cpp-23-24-geometry.hpp"

Vector::Vector() : x_(0), y_(0) {}
Vector::Vector(int64_t pointx, int64_t pointy) : x_(pointx), y_(pointy) {}

int64_t Vector::GetX() const { return x_; }
int64_t Vector::GetY() const { return y_; }
int64_t Vector::operator*(const Vector& other) const {
  return x_ * other.x_ + y_ * other.y_;
}
int64_t Vector::operator^(const Vector& other) const {
  return x_ * other.y_ - y_ * other.x_;
}

Vector& Vector::operator+=(const Vector& other) {
  x_ += other.x_;
  y_ += other.y_;
  return *this;
}

Vector& Vector::operator-=(const Vector& other) {
  x_ -= other.x_;
  y_ -= other.y_;
  return *this;
}

Vector& Vector::operator*=(int64_t scalar) {
  x_ *= scalar;
  y_ *= scalar;
  return *this;
}

Vector Vector::operator-() const { return Vector(-x_, -y_); }

Point::Point(int64_t point1, int64_t point2) : x_(point1), y_(point2) {}

int64_t Point::GetX() const { return x_; }
int64_t Point::GetY() const { return y_; }
void Point::Move(const Vector& vec) {
  x_ += vec.GetX();
  y_ += vec.GetY();
}
bool Point::ContainsPoint(const Point& point) const {
  return x_ == point.GetX() && y_ == point.GetY();
}
bool Point::CrossSegment(const Segment& segment) const {
  Vector vec1(segment.GetA().GetX() - x_, segment.GetA().GetY() - y_);
  Vector vec2(segment.GetB().GetX() - x_, segment.GetB().GetY() - y_);
  int64_t vector_p = vec1 ^ vec2;
  int64_t scalar_p = vec1 * vec2;
  return 0 == vector_p && scalar_p <= 0;
}
Point* Point::Clone() const { return new Point(x_, y_); }

Vector operator-(const Point& point1, const Point& point2) {
  return Vector(point1.GetX() - point2.GetX(), point1.GetY() - point2.GetY());
}

Segment::Segment(Point point1, Point point2) : a_(point1), b_(point2) {}

Point Segment::GetA() const { return a_; }
Point Segment::GetB() const { return b_; }
void Segment::Move(const Vector& vec) {
  a_.Move(vec);
  b_.Move(vec);
}
bool Segment::ContainsPoint(const Point& point) const {
  Vector vec1(a_.GetX() - point.GetX(), a_.GetY() - point.GetY());
  Vector vec2(b_.GetX() - point.GetX(), b_.GetY() - point.GetY());
  int64_t vector_p = vec1 ^ vec2;
  int64_t scalar_p = vec1 * vec2;
  return 0 == vector_p && scalar_p <= 0;
}
bool Segment::CrossSegment(const Segment& segment) const {
  Ray ray1(a_, b_);
  Ray ray2(b_, a_);
  return ray1.CrossSegment(segment) && ray2.CrossSegment(segment);
}
Segment* Segment::Clone() const { return new Segment(a_, b_); }

Line::Line(Point point1, Point point2) : a_(point1), b_(point2) {}
int Line::GetA() const { return b_.GetY() - a_.GetY(); }
int Line::GetB() const { return a_.GetX() - b_.GetX(); }
int Line::GetC() const { return b_.GetX() * a_.GetY() - a_.GetX() * b_.GetY(); }
void Line::Move(const Vector& vec) {
  a_.Move(vec);
  b_.Move(vec);
}
bool Line::ContainsPoint(const Point& point) const {
  return GetA() * point.GetX() + GetB() * point.GetY() + GetC() == 0;
}
bool Line::CrossSegment(const Segment& segment) const {
  return (GetA() * segment.GetA().GetX() + GetB() * segment.GetA().GetY() +
          GetC()) *
             (GetA() * segment.GetB().GetX() + GetB() * segment.GetB().GetY() +
              GetC()) <=
         0;
}
Line* Line::Clone() const { return new Line(a_, b_); }

Ray::Ray(Point point1, Point point2) : a_(point1), b_(point2) {}
Point Ray::GetA() const { return a_; }
Vector Ray::GetVector() const {
  return Vector(b_.GetX() - a_.GetX(), b_.GetY() - a_.GetY());
}
void Ray::Move(const Vector& vec) {
  a_.Move(vec);
  b_.Move(vec);
}
bool Ray::ContainsPoint(const Point& point) const {
  Vector vector1 = GetVector();
  Vector vector2(point.GetX() - a_.GetX(), point.GetY() - a_.GetY());
  int64_t scalar_p = vector1 * vector2;
  int64_t vector_p = vector1 ^ vector2;
  return (scalar_p >= 0) && (vector_p == 0);
}
bool Ray::CrossSegment(const Segment& segment) const {
  Vector vector1(segment.GetA().GetX() - a_.GetX(),
                 segment.GetA().GetY() - a_.GetY());
  Vector vector2(segment.GetB().GetX() - a_.GetX(),
                 segment.GetB().GetY() - a_.GetY());
  Vector vector3 = GetVector();
  Vector vector4(segment.GetA().GetX() - segment.GetB().GetX(),
                 segment.GetA().GetY() - segment.GetB().GetY());
  int64_t res1 = vector1 ^ vector2;
  int64_t res2 = vector4 ^ vector3;
  Line line(a_, b_);
  if (res2 != 0) {
    return ((res1 * res2 > 0) && (line.CrossSegment(segment))) ||
           a_.CrossSegment(segment);
  }
  return ContainsPoint(segment.GetA()) || ContainsPoint(segment.GetB());
}
Ray* Ray::Clone() const { return new Ray(a_, b_); }

Circle::Circle(Point point, size_t radius) : a_(point), r_(radius) {}
Point Circle::GetCentre() const { return a_; }
size_t Circle::GetRadius() const { return r_; }
void Circle::Move(const Vector& vec) { a_.Move(vec); }
bool Circle::ContainsPoint(const Point& point) const {
  int64_t distance = (point.GetX() - a_.GetX()) * (point.GetX() - a_.GetX()) +
                     (point.GetY() - a_.GetY()) * (point.GetY() - a_.GetY());
  int64_t radius = r_;
  return distance <= radius * radius;
}
bool Circle::CrossSegment(const Segment& segment) const {
  int64_t radius = r_;
  Vector vector1(segment.GetA().GetX() - a_.GetX(),
                 segment.GetA().GetY() - a_.GetY());
  Vector vector2(segment.GetB().GetX() - a_.GetX(),
                 segment.GetB().GetY() - a_.GetY());
  Vector vector3(segment.GetA().GetX() - segment.GetB().GetX(),
                 segment.GetA().GetY() - segment.GetB().GetY());
  Vector vector4(vector3.GetY(), -vector3.GetX());
  if ((vector1 ^ vector2) * (vector1 ^ vector2) >
      radius * radius *
          (vector3.GetX() * vector3.GetX() + vector3.GetY() * vector3.GetY())) {
    return false;
  }
  Point newpoint = a_;
  newpoint.Move(vector4);
  Line line(a_, newpoint);
  if ((segment.GetA().GetX() - a_.GetX()) *
                  (segment.GetA().GetX() - a_.GetX()) +
              (segment.GetA().GetY() - a_.GetY()) *
                  (segment.GetA().GetY() - a_.GetY()) >=
          radius * radius ||
      (segment.GetB().GetX() - a_.GetX()) *
                  (segment.GetB().GetX() - a_.GetX()) +
              (segment.GetB().GetY() - a_.GetY()) *
                  (segment.GetB().GetY() - a_.GetY()) >=
          radius * radius) {
    return line.CrossSegment(segment);
  }
  return false;
}
Circle* Circle::Clone() const { return new Circle(a_, r_); }
