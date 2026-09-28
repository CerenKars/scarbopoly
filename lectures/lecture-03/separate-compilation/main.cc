// client code
import point;
import <iostream>;

int main() {
	Point p {1,2};
	p = p + p;
	std::cout << p.x << "," << p.y << std::endl;
}
