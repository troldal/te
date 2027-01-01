//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
#include "common/test.hpp"
#include "shape.hpp"

namespace te = boost::te;

// The library has never seen this type
struct Square {
  double side;
  double area() const { return side * side; }
  void scale(double factor) { side *= factor; }
};

test should_call_a_type_of_the_host_in_the_library = [] {
  te::poly<Shape> shape{Square{3}};
  expect(9 == shape.area());
  expect(36 == scale_and_get_area(shape));
  expect(36 == shape.area());
};

test should_copy_a_type_of_the_host_in_the_library = [] {
  te::poly<Shape> shape{Square{3}};
  te::poly<Shape> copy = copy_shape(shape);
  shape.scale(2);
  expect(9 == copy.area());
};

test should_call_a_type_of_the_library_in_the_host = [] {
  te::poly<Shape> shape = make_shape();
  expect(3 == shape.area());
  shape = Square{2};
  expect(4 == shape.area());
};
