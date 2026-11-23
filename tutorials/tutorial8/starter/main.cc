#include <iostream>
#include <string>
#include <typeinfo>
#include <variant>
using namespace std;

// ---------------------------------------------------------------------
// Part A: shapes that can only be equal to shapes of their own kind
// ---------------------------------------------------------------------
class Shape {
public:
  virtual ~Shape() {}
  virtual bool equals(const Shape &other) const = 0;
  virtual string describe() const = 0;
};

class Circle: public Shape {
  int radius;

public:
  Circle(int radius): radius{radius} {}
  int getRadius() const { return radius; }

  // TODO: a Circle is equal to another Circle with the same radius, and to
  // nothing else (not to a Rectangle, and never an error). The parameter can
  // be any kind of Shape: how can you find out whether it is a Circle?
  bool equals(const Shape &other) const override {
    return false;
  }

  string describe() const override {
    return "Circle(r=" + to_string(radius) + ")";
  }
};

class Rectangle: public Shape {
  int width, height;

public:
  Rectangle(int width, int height): width{width}, height{height} {}

  // TODO: a Rectangle is equal to another Rectangle with the same width and
  // the same height, and to nothing else (never an error). A Square is a kind
  // of Rectangle, so a Square and a Rectangle with the same width and height
  // are equal. Square does not define its own equals.
  bool equals(const Shape &other) const override {
    return false;
  }

  string describe() const override {
    return "Rectangle(" + to_string(width) + "x" + to_string(height) + ")";
  }
};

class Square: public Rectangle {
  int side;

public:
  Square(int side): Rectangle{side, side}, side{side} {}
  string describe() const override {
    return "Square(s=" + to_string(side) + ")";
  }
};

// TODO: return the radius of s if s is a Circle. A Circle has a getRadius
// method that other shapes do not have. If s is not a Circle, this function
// must throw std::bad_cast (the harness catches it). Is there a cast that
// throws when it fails?
int radiusOf(const Shape &s) {
  return 0;
}

// ---------------------------------------------------------------------
// Part B: variants
// ---------------------------------------------------------------------
// A Value is empty, an int, or a string. (An empty variant holds monostate.)
using Value = variant<monostate, int, string>;

// TODO: return "empty", "int" or "string", depending on what v holds.
string typeName(const Value &v) {
  return "";
}

// TODO: two ints: return their sum. Two strings: return a followed by b.
// Anything else (different types, or an empty value): throw
// std::bad_variant_access. (The harness catches it.)
Value add(const Value &a, const Value &b) {
  return Value{};
}

// ---------------------------------------------------------------------
// Test harness: DO NOT MODIFY.
// ---------------------------------------------------------------------
void printValue(const Value &v) {
  if (holds_alternative<int>(v)) cout << get<int>(v);
  else if (holds_alternative<string>(v)) cout << "\"" << get<string>(v) << "\"";
  else cout << "<empty>";
}

int main() {
  Shape *shapes[10];
  int numShapes = 0;
  Value slots[5];   // every slot starts out empty
  string cmd;

  while (cin >> cmd && cmd != "q") {
    // Part A commands
    if (cmd == "circle") {
      int r;
      cin >> r;
      shapes[numShapes++] = new Circle{r};
    } else if (cmd == "rect") {
      int w, h;
      cin >> w >> h;
      shapes[numShapes++] = new Rectangle{w, h};
    } else if (cmd == "square") {
      int side;
      cin >> side;
      shapes[numShapes++] = new Square{side};
    } else if (cmd == "eq") {
      int i, j;
      cin >> i >> j;
      cout << "Equal: " << (shapes[i]->equals(*shapes[j]) ? "yes" : "no")
           << endl;
    } else if (cmd == "radius") {
      int i;
      cin >> i;
      try {
        int r = radiusOf(*shapes[i]);
        cout << "Radius: " << r << endl;
      } catch (const bad_cast &) {
        cout << "Not a circle" << endl;
      }
    } else if (cmd == "shapes") {
      cout << "Shapes: " << numShapes << endl;
      for (int i = 0; i < numShapes; ++i) {
        cout << i << ": " << shapes[i]->describe() << endl;
      }
    // Part B commands
    } else if (cmd == "seti") {
      int i, n;
      cin >> i >> n;
      slots[i] = n;
    } else if (cmd == "sets") {
      int i;
      string word;
      cin >> i >> word;
      slots[i] = word;
    } else if (cmd == "clear") {
      int i;
      cin >> i;
      slots[i] = Value{};
    } else if (cmd == "type") {
      int i;
      cin >> i;
      cout << "Type of " << i << ": " << typeName(slots[i]) << endl;
    } else if (cmd == "add") {
      int i, j, k;
      cin >> i >> j >> k;
      try {
        slots[k] = add(slots[i], slots[j]);
      } catch (const bad_variant_access &) {
        cout << "Error: cannot add" << endl;
      }
    } else if (cmd == "vals") {
      cout << "Values:" << endl;
      for (int i = 0; i < 5; ++i) {
        cout << i << ": ";
        printValue(slots[i]);
        cout << endl;
      }
    }
  }

  for (int i = 0; i < numShapes; ++i) delete shapes[i];
}
