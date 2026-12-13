#ifndef ENTITY_H
#define ENTITY_H

class Entity{
public:
	Entity(); 

	int getX() const { return x; }
	int getY() const { return y; }
	void setPosition(int newX, int newY) { x = newX; y = newY; } 

private:
	int x;
	int y;
};

#endif