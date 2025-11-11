#pragma once

class Vector2;
class Rect
{
public:
	float left, top, right, bottom;

	Rect();
	Rect(float left, float top, float right, float bottom);
	Rect(Vector2 left_top, Vector2 right_bottom);

	Rect operator+ (Vector2 target);
	Rect operator+ (Rect target);

	void operator+= (Vector2 target);
	void operator-= (Vector2 target);
	void operator+= (Rect target);
};