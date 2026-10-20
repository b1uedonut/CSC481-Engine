
#include "Physics.h"

//Applys a force to an inputted object
void applyPhysics(Object* obj, float forceX, float forceY, float magnitute) {
	float PosX = forceX * magnitute; 
	float PosY = forceY * magnitute; 

	if (hasComponent(obj, "targetPosX")) {
		PosX += obj->getComponent<float>("targetPosX") - obj->posX;
		//PosX += (obj->targetPosX - obj->posX);
	}
	if (hasComponent(obj, "targetPosY")) {
		PosY += obj->getComponent<float>("targetPosY") - obj->posY;//Add the direction of the force to the direction of the target position
		//PosY += (obj->targetPosY - obj->posY);
	}
	
	float mag = sqrtf((powf(PosX, 2) + powf(PosY, 2)));
	if (mag != 0) {
		PosX /= mag;
		PosY /= mag; //Get the unit vector of the addition
	}
	else {
		PosX = 0;
		PosY = 0;
	}

	PosX *= magnitute;
	PosY *= magnitute; //Multiply by the magnitude

	PosX += obj->posX; //The new X position we want to go to
	PosY += obj->posY; //The new Y position we want to go to

	changeTargetPosition(obj, PosX, PosY); //Changing the target position of the inputted object
}
