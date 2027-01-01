//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
#include "shape.hpp"

namespace {
struct Circle {
  double r;
  double area() const { return 3 * r * r; }
  void scale(double factor) { r *= factor; }
};
}  // namespace

double scale_and_get_area(boost::te::poly<Shape> &shape) {
  shape.scale(2);
  return shape.area();
}

boost::te::poly<Shape> copy_shape(boost::te::poly<Shape> const &shape) {
  return shape;
}

boost::te::poly<Shape> make_shape() { return Circle{1}; }
