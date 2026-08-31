
//#include "Sprite/Sprites.h"

typedef struct{
	const char* name;
	int width;
	int height;
	//Sprites* sRend = nullptr;
	// _Bool hasGravity = false;
	//Physics
} Object;


Object* createObject(const char* name, int width, int height);
void destroyObject(Object* obj);

//Object* createObject(char* name, int width, int height, Sprites* sRend);