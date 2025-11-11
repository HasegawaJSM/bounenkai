#include "Rect.h"
#include "Vector2.h"

Rect::Rect() : left(0), top(0), right(0), bottom(0) {

}

Rect::Rect(float left, float top, float right, float bottom) {
	this->left = left;
	this->top = top;
	this->right = right;
	this->bottom = bottom;
}

Rect::Rect(Vector2 left_top, Vector2 right_bottom) {
	this->left = left_top.x;
	this->top = left_top.y;
	this->right = right_bottom.x;
	this->bottom = right_bottom.y;
}


Rect Rect::operator+ (Vector2 target) {
	float l = this->left + target.x;
	float t = this->top + target.y;
	float r = this->right + target.x;
	float b = this->bottom + target.y;

	return { l,t,r,b };
}

void Rect::operator+= (Vector2 target) {
	this->left += target.x;
	this->top += target.y;
	this->right += target.x;
	this->bottom += target.y;
}

void Rect::operator-= (Vector2 target) {
	this->left -= target.x;
	this->top -= target.y;
	this->right -= target.x;
	this->bottom -= target.y;
}

void Rect::operator+= (Rect target) {
	this->left += target.left;
	this->top += target.top;
	this->right += target.right;
	this->bottom += target.bottom;
}

Rect Rect::operator+ (Rect target) {
	float l = this->left + target.left;
	float t = this->top + target.top;
	float r = this->right + target.right;
	float b = this->bottom + target.bottom;

	return { l,t,r,b };
}