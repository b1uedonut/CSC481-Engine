
#include "Physics.h"

//Applys a force to an inputted object
void applyPhysics(Object* obj, float forceX, float forceY, float magnitute) {
	float PosX = forceX * magnitute; //The new position in the X direction
	float PosY = forceY * magnitute; //The new position in the Y direction

	PosX += obj->posX; //The new X position we want to go to
	PosY += obj->posY; //The new Y position we want to go to

	changeTargetPosition(obj, PosX, PosY); //Changing the target position of the inputted object
}