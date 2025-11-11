#pragma once
class Vector2
{
public:
	float x, y;

	Vector2();
	Vector2(float x, float y);
	~Vector2();

	void operator+= (float target);
	void operator-= (float target);
	void operator*= (float target);
	void operator+= (Vector2 target);
	void operator-= (Vector2 target);
	Vector2 operator+(Vector2 target);
	Vector2 operator-(Vector2 target);
	Vector2 operator*(float target);
	Vector2 operator/(float target);
};