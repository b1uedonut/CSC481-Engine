
//#include "Sprite/Sprites.h"

typedef struct{
	const char* name;
	int width;
	int height;
	int posX;
	int posY;
	//Sprites* sRend = nullptr;
	// bool hasGravity = false;
	//Physics
} Object;


Object* createObject(const char* name, int width, int height, int posX, int posY);
void destroyObject(Object* obj);

//Object* createObject(char* name, int width, int height, Sprites* sRend);