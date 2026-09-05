
#include "Physics.h"

void applyPhysics(Object* obj, float forceX, float forceY, float magnitute) {
	float PosX = forceX * magnitute;
	float PosY = forceY * magnitute;

	PosX += obj->posX;
	PosY += obj->posY;

	changeTargetPosition(obj, PosX, PosY);
}