
#include "../Sprite/SpriteV2.h"

typedef struct{
	const char* name;
	int width;
	int height;
	int posX;
	int posY;
	Sprite* sRend;
	// bool hasGravity = false;
	//Physics
} Object;


Object* createObject(const char* name, int width, int height, int posX, int posY);
void destroyObject(Object* obj);

Object* createObject(const char* name, int width, int height, int posX, int posY, Sprite* sRend);