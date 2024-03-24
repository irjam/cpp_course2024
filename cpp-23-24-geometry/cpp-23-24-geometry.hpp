#pragma once
#include <cmath>
#include <iostream>

class Vector {
public:
  Vector();
  Vector(int64_t x_, int64_t y_);

  int64_t GetX() const;
  int64_t GetY() const;
  int64_t operator*(const Vector& other) const;
  int64_t operator^(const Vector& other) const;
  Vector &operator+=(const Vector& other);
  Vector &operator-=(const Vector& other);
  Vector &operator*=(const int64_t scalar);
  Vector operator-() const;

private:
  int64_t x = 0;
  int64_t y = 0;
};

class Point;
class Segment;

class IShape {
public:
  virtual void Move(const Vector& v);
  virtual bool ContainsPoint(const Point& a);
  virtual bool CrossSegment(const Segment& a);
  virtual IShape* Clone();
};

class Point : public IShape {
public:
  Point(int64_t x_, int64_t y_);

  int64_t GetX() const;
  int64_t GetY() const;
  void Move(const Vector& v);
  bool ContainsPoint(const Point& a);
  bool CrossSegment(const Segment& a);
  IShape* Clone();

private:
  int64_t x = 0;
  int64_t y = 0;
};

class Segment : public IShape {
public:
  Segment(Point a, Point b);

  Point GetA() const;
  Point GetB() const;
  void Move(const Vector& v);
  bool ContainsPoint(const Point& a);
  bool CrossSegment(const Segment& a);
  IShape* Clone();

private:
  Point a;
  Point b;
};

class Line : public IShape {
public:
  Line(Point a, Point b);
  int GetA() const;
  int GetB() const;
  int GetC() const;
  void Move(const Vector& v);
  bool ContainsPoint(const Point& a);
  bool CrossSegment(const Segment& a);
  IShape* Clone();

private:
  Point a;
  Point b;
};

class Ray : public IShape {
public:
  Ray(Point a, Point b);
  Point GetA() const;
  Vector GetVector() const;
  void Move(const Vector& v);
  bool ContainsPoint(const Point& a);
  bool CrossSegment(const Segment& a);
  IShape* Clone();

private:
  Point a;
  Point b;
};

class Circle : public IShape {
public:
  Circle(Point a, size_t r);
  Point GetCenter() const;
  size_t GetRadius() const;
  void Move(const Vector& v);
  bool ContainsPoint(const Point& a);
  bool CrossSegment(const Segment& a);
  IShape* Clone();

private:
  Point a;
  size_t r;
};
