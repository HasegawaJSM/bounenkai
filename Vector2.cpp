#include "Vector2.h"

Vector2::Vector2() {

}

Vector2::Vector2(float x, float y) {
	this->x = x;
	this->y = y;
}

Vector2::~Vector2() {

}

void Vector2::operator+= (float target) {
	this->x += target;
	this->y += target;
}

void Vector2::operator-= (float target) {
	this->x -= target;
	this->y -= target;
}

void Vector2::operator*= (float target) {
	this->x *= target;
	this->y *= target;
}

void Vector2::operator+= (Vector2 target) {
	this->x += target.x;
	this->y += target.y;
}

void Vector2::operator-= (Vector2 target) {
	this->x -= target.x;
	this->y -= target.y;
}

Vector2 Vector2::operator+(Vector2 target) {
	float x = this->x + target.x;
	float y = this->y + target.y;
	return Vector2(x, y);
}

Vector2 Vector2::operator-(Vector2 target) {
	float x = this->x - target.x;
	float y = this->y - target.y;
	return Vector2(x, y);
}

Vector2 Vector2::operator*(float target) {
	float x = this->x * target;
	float y = this->y * target;
	return Vector2(x, y);
}

Vector2 Vector2::operator/(float target) {
	float x = this->x / target;
	float y = this->y / target;
	return Vector2(x, y);
}