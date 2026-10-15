#include "Object.h"
#include <cstdlib>


void destroyObject(Object* obj) {
	obj->objComponents.clear();
	free(obj);
}


Object* createObject(const char* name, int objectID, int width, int height, float posX, float posY) {
	Object* newObject = (Object*)malloc(sizeof(Object)); //Construct a new object
	if (newObject) {
		newObject->name = name;
		newObject->objectId = objectID;
		newObject->width = width;
		newObject->height = height;
		newObject->posX = posX;
		newObject->posY = posY;
		//newObject->targetPosX = posX;
		//newObject->targetPosY = posY;
		//newObject->speed = speed;
		//newObject->jumpSpeed = jumpSpeed;
		//newObject->sRend = sRend;
		//newObject->gravity = gravity;
		//newObject->collisionBox = new SDL_FRect(posX, posY, width, height);
	}
	return newObject;
}


void changeTargetPosition(Object* obj, float newPosX, float newPosY) { //Change the target position of the object
	if (hasComponent(obj, "targetPosX") && hasComponent(obj, "targetPosX")) {
		setComponent(obj, "targetPosX", newPosX);
		setComponent(obj, "targetPosY", newPosY);
		//obj->targetPosX = newPosX;
		//obj->targetPosY = newPosY;
	}	
}

void updateObject(Object* obj, float deltaTime) { //Move the object towards the target position
	if (hasComponent(obj, "targetPosX") && hasComponent(obj, "targetPosX")) {
		float distLeftX = getComponent<float>(obj, "targetPosX") - obj->posX;
		float distLeftY = getComponent<float>(obj, "targetPosY") - obj->posY;
		//float distLeftX = obj->targetPosX - obj->posX;
		//float distLeftY = obj->targetPosY - obj->posY;
		if (abs(distLeftX) > 0.05) {
			if (hasComponent(obj, "speed")) {
				obj->posX += (getComponent<float>(obj, "speed") * (distLeftX / abs(distLeftX)) * deltaTime); //Move the object in the X direction
				//obj->posX += (obj->speed * (distLeftX / abs(distLeftX)) * deltaTime);
			}
			if (hasComponent(obj, "collisionBox")) {
				SDL_FRect* collisionBox = getComponent<SDL_FRect*>(obj, "collisionBox");
				collisionBox->x = obj->posX; //Update the collision box to the objects position
				setComponent(obj, "collisionBox", collisionBox);
				//obj->collisionBox->x = obj->posX; 
			}
		}
		if (abs(distLeftY) > 0.05) {
			if (hasComponent(obj, "jumpSpeed")) {
				obj->posY += (getComponent<float>(obj, "jumpSpeed") * (distLeftY / abs(distLeftY)) * deltaTime); //Move the object in the Y direction
				//obj->posY += (obj->jumpSpeed * (distLeftY / abs(distLeftY)) * deltaTime); //Move the object in the Y direction
			}
			if (hasComponent(obj, "collisionBox")) {
				SDL_FRect* collisionBox = getComponent<SDL_FRect*>(obj, "collisionBox");
				collisionBox->y = obj->posY; //Update collision box
				setComponent(obj, "collisionBox", collisionBox);
			}
			//obj->collisionBox->y = obj->posY;
		}
		if (hasComponent(obj, "gravity")) {
			float gravity = getComponent<float>(obj, "gravity");
			if (gravity != 0) {
				obj->posY += (gravity * 10 * deltaTime);
				if (hasComponent(obj, "targetPosY")) {
					float targetPosY = getComponent<float>(obj, "targetPosY");
					targetPosY += gravity * 10 * deltaTime;  //We update the target position to account for gravity
					setComponent(obj, "targetPosY", targetPosY);
				}
				if (hasComponent(obj, "collisionBox")) {
					SDL_FRect* collisionBox = getComponent<SDL_FRect*>(obj, "collisionBox");
					collisionBox->y = obj->posY;
					setComponent(obj, "collisionBox", collisionBox);
				}
			}
			//if (obj->gravity != 0) { //If the object has gravity, apply gravity
			//	obj->posY += (obj->gravity * 10 * deltaTime);
			//	obj->targetPosY += (obj->gravity * 10 * deltaTime); //We update the target position to account for gravity
			//	obj->collisionBox->y = obj->posY;
			//}
		}
	}
	
}

void setComponent(Object* obj, const std::string& key, Component value) {
	obj->objComponents[key] = value;
}

bool hasComponent(Object* obj, const std::string& key){
	return obj->objComponents.find(key) != obj->objComponents.end();
}