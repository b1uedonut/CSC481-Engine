#include "Object.h"
#include <cstdlib>


void destroyObject(Object* obj) {
	if (hasComponent(obj, "sprite")) {
		destroySprite(obj->getComponent<Sprite*>("sprite"));
	}
	obj->objComponents.clear();
	delete obj;
}


Object::Object(const char* name, int objectID, int width, int height, float posX, float posY) {
	//Object* newObject = (Object*)malloc(sizeof(Object)); //Construct a new object
	this->name = name;
	this->objectId = objectID;
	this->width = width;
	this->height = height;
	this->posX = posX;
	this->posY = posY;
	//if (newObject) {
		//newObject->targetPosX = posX;
		//newObject->targetPosY = posY;
		//newObject->speed = speed;
		//newObject->jumpSpeed = jumpSpeed;
		//newObject->sRend = sRend;
		//newObject->gravity = gravity;
		//newObject->collisionBox = new SDL_FRect(posX, posY, width, height);
	//}
}


void changeTargetPosition(Object* obj, float newPosX, float newPosY) { //Change the target position of the object
	if (hasComponent(obj, "targetPosX") && hasComponent(obj, "targetPosX")) {
		setComponent(obj, "targetPosX", newPosX);
		setComponent(obj, "targetPosY", newPosY);
		//obj->targetPosX = newPosX;
		//obj->targetPosY = newPosY;
	}	
}

void updateServerObject(Object* obj) { 
	if (hasComponent(obj, "collisionBox")) {
		SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
		collisionBox->x = obj->posX; //Update the collision box to the objects position
		collisionBox->y = obj->posY; //Update collision box
		setComponent(obj, "collisionBox", collisionBox);
	}
}


void updateObject(Object* obj, float deltaTime) { //Move the object towards the target position
	if (hasComponent(obj, "targetPosX") && hasComponent(obj, "targetPosX")) {
		float distLeftX = obj->getComponent<float>("targetPosX") - obj->posX;
		float distLeftY = obj->getComponent<float>( "targetPosY") - obj->posY;
		//float distLeftX = obj->targetPosX - obj->posX;
		//float distLeftY = obj->targetPosY - obj->posY;
		if (abs(distLeftX) > 0.05) {
			if (hasComponent(obj, "speed")) {
				obj->posX += (obj->getComponent<float>("speed") * (distLeftX / abs(distLeftX)) * deltaTime); //Move the object in the X direction
				//obj->posX += (obj->speed * (distLeftX / abs(distLeftX)) * deltaTime);
			}
			if (hasComponent(obj, "collisionBox")) {
				SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
				collisionBox->x = obj->posX; //Update the collision box to the objects position
				setComponent(obj, "collisionBox", collisionBox);
				//obj->collisionBox->x = obj->posX; 
			}
		}
		if (abs(distLeftY) > 0.05) {
			if (hasComponent(obj, "jumpSpeed")) {
				obj->posY += (obj->getComponent<float>("jumpSpeed") * (distLeftY / abs(distLeftY)) * deltaTime); //Move the object in the Y direction
				//obj->posY += (obj->jumpSpeed * (distLeftY / abs(distLeftY)) * deltaTime); //Move the object in the Y direction
			}
			if (hasComponent(obj, "collisionBox")) {
				SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
				collisionBox->y = obj->posY; //Update collision box
				setComponent(obj, "collisionBox", collisionBox);
			}
			//obj->collisionBox->y = obj->posY;
		}
		if (hasComponent(obj, "gravity")) {
			float gravity = obj->getComponent<float>("gravity");
			if (gravity != 0) {
				obj->posY += (gravity * 10 * deltaTime);
				if (hasComponent(obj, "targetPosY")) {
					float targetPosY = obj->getComponent<float>("targetPosY");
					targetPosY += gravity * 10 * deltaTime;  //We update the target position to account for gravity
					setComponent(obj, "targetPosY", targetPosY);
				}
				if (hasComponent(obj, "collisionBox")) {
					SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
					collisionBox->y = obj->posY;
					setComponent(obj, "collisionBox", collisionBox);
				}
			}
			if (hasComponent(obj, "gravity")) { //If the object has gravity, apply gravity
				float gravity = obj->getComponent<float>("gravity");
				obj->posY += (gravity * 10 * deltaTime);
				setComponent(obj, "targetPosY", obj->getComponent<float>("targetPosY") + (gravity * 10 * deltaTime));  //We update the target position to account for gravity
				if (hasComponent(obj, "collisionBox")) {
					SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
					collisionBox->y = obj->posY;
					setComponent(obj, "collisionBox", collisionBox);
				}
			}
		}
	}
	
}

void setComponent(Object* obj, const std::string& key, Component value) {
	obj->objComponents[key] = value;
}

bool hasComponent(Object* obj, const std::string& key){
	return obj->objComponents.find(key) != obj->objComponents.end();
}