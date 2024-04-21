#include "cpp-23-24-geometry.hpp"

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

IShape* Point::Clone() const { return new Point(x_, y_); }

Vector operator-(const Point& point1, const Point& point2) {
  return Vector(point1.GetX() - point2.GetX(), point1.GetY() - point2.GetY());
}

Segment::Segment(const Point& point1, const Point& point2)
    : a_(point1), b_(point2) {}

Point Segment::GetA() const { return a_; }

Point Segment::GetB() const { return b_; }

void Segment::Move(const Vector& vec) {
  a_.Move(vec);
  b_.Move(vec);
}

bool Segment::ContainsPoint(const Point& point) const {
  return point.CrossSegment(*this);
}

bool Segment::CrossSegment(const Segment& segment) const {
  Ray ray1(a_, b_);
  Ray ray2(b_, a_);
  return ray1.CrossSegment(segment) && ray2.CrossSegment(segment);
}

IShape* Segment::Clone() const { return new Segment(a_, b_); }

Line::Line(const Point& point1, const Point& point2) : a_(point1), b_(point2) {}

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

IShape* Line::Clone() const { return new Line(a_, b_); }

Ray::Ray(const Point& point1, const Point& point2) : a_(point1), b_(point2) {}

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
  Vector vector_heada(segment.GetA().GetX() - a_.GetX(),
                      segment.GetA().GetY() - a_.GetY());
  Vector vector_taila(segment.GetB().GetX() - a_.GetX(),
                      segment.GetB().GetY() - a_.GetY());
  Vector vector_a = GetVector();
  Vector vector_headtail(segment.GetA().GetX() - segment.GetB().GetX(),
                         segment.GetA().GetY() - segment.GetB().GetY());
  // head and tail of segment
  int64_t res1 = vector_heada ^ vector_taila;
  int64_t res2 = vector_headtail ^ vector_a;
  Line line(a_, b_);
  if (res2 != 0) {
    return ((res1 * res2 > 0) && (line.CrossSegment(segment))) ||
           a_.CrossSegment(segment);
  }
  return ContainsPoint(segment.GetA()) || ContainsPoint(segment.GetB());
}

IShape* Ray::Clone() const { return new Ray(a_, b_); }

Circle::Circle(const Point& point, size_t radius) : a_(point), r_(radius) {}

Point Circle::GetCentre() const { return a_; }

size_t Circle::GetRadius() const { return r_; }

void Circle::Move(const Vector& vec) { a_.Move(vec); }

bool Circle::ContainsPoint(const Point& point) const {
  int64_t distance = (point.GetX() - a_.GetX()) * (point.GetX() - a_.GetX()) +
                     (point.GetY() - a_.GetY()) * (point.GetY() - a_.GetY());
  int64_t r_squre = r_ * r_;
  return distance <= r_squre;
}

bool Circle::CrossSegment(const Segment& segment) const {
  int64_t r_squre = r_ * r_;
  Vector vector_heada(segment.GetA().GetX() - a_.GetX(),
                      segment.GetA().GetY() - a_.GetY());
  Vector vector_taila(segment.GetB().GetX() - a_.GetX(),
                      segment.GetB().GetY() - a_.GetY());
  Vector vector_headtail(segment.GetA().GetX() - segment.GetB().GetX(),
                         segment.GetA().GetY() - segment.GetB().GetY());
  Vector vector_ortoheadtail(vector_headtail.GetY(), -vector_headtail.GetX());
  if ((vector_heada ^ vector_taila) * (vector_heada ^ vector_taila) >
      r_squre * (vector_headtail.GetX() * vector_headtail.GetX() +
                 vector_headtail.GetY() * vector_headtail.GetY())) {
    return false;
  }
  Point newpoint = a_;
  newpoint.Move(vector_ortoheadtail);
  Line line(a_, newpoint);
  int64_t heada_squre = (segment.GetA().GetX() - a_.GetX()) *
                  (segment.GetA().GetX() - a_.GetX()) +
              (segment.GetA().GetY() - a_.GetY()) *
                  (segment.GetA().GetY() - a_.GetY());
  int64_t taila_squre = (segment.GetB().GetX() - a_.GetX()) *
                  (segment.GetB().GetX() - a_.GetX()) +
              (segment.GetB().GetY() - a_.GetY()) *
                  (segment.GetB().GetY() - a_.GetY());
  if (heada_squre >= r_squre || taila_squre >= r_squre) {
    return line.CrossSegment(segment);
  }
  return false;
}

IShape* Circle::Clone() const { return new Circle(a_, r_); }
