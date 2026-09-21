#pragma once
class TriangleIttem
{
public:
	TriangleIttem();
	TriangleIttem(int a, int b, int c);
	void setSides(int a, int b, int c);
	void printTri();
	bool isTriangle();
	int calperimeter();
	float calarea();
	bool isRightTriangle();
	void flow();
	inline  float getArea() {return m_area;}
	inline float getUArea() {return m_uarea;}
	inline int getScore() {return m_score;}
	inline int getPerimeter() {return m_perimeter;}
	inline int getUPerimeter() {return m_uperimeter;}
	inline int getA() {return m_a;}
	inline int getB() {return m_b;}
	inline int getC() {return m_c;}
private:
	float m_area;
	float m_uarea;
	int m_a;
	int m_b;
	int m_c; 
	int m_perimeter;
	int m_uperimeter;	
	int m_score;
	};