//interface (point.cc)
export module point; 

export struct Point {
       int x,y;
};

export Point operator+(const Point &p1, const Point &p2);
