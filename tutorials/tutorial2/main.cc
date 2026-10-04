import <iostream>;
import <string>;

using namespace std;

struct Party {
  string pokemon[6];
  int size = 0;
};

// Fill in the return type and arguments
___ operator>>(___, ___) {
  // Fill in this operator overload
}

// Fill in the return type and arguments
___ operator<<(___, ___) {
  // Fill in this operator overload
}

// For operator-, argument and return types are given
Party operator-(const Party& fl, int index) {\
  // Fill in this operator overload
}

int main() {
  Party theList;
  char c;
  while (cin >> c) {
    // Quit Program
    if (c == 'q') {
      break;
    } else if (c == 'c') {
      // Add pokemon
      cin >> theList;
    } else if (c == 'p') {
      // Print pokemon
      cout << theList;
    } else if (c == 'r') {
      // Remove pokemon at index
      int index;
      cin >> index;
      theList = theList - index;
    }
  }
}
