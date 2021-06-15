#ifndef _MAPSYSTEM_H
#define _MAPSYSTEM_H

#include <vector>

class MapSystem
{
public:
	MapSystem();
	//void decode(String imgTxt);
	void loadMap();
	void printMap();

private:



	void decode(std::vector<unsigned char> png);
	void next();

	bool testMode = false;

	//-------------------Map file-------------------

	//New Map? Update those:

	const static int mapWidthPixels = 86;
	const static int mapHeightPixels = 85;
	unsigned char mapArr[mapWidthPixels][mapHeightPixels][4];
	const char* mapFilebase64 = "iVBORw0KGgoAAAANSUhEUgAAAFYAAABVCAMAAADkHONrAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAASUExURf///wAAAJGRkUBAQEz/AP8AABp0Tk8AAAAJcEhZcwAADr8AAA6/ATgFUyQAAACtSURBVFhH7dXbDoMgFETRQ7X//8sdZIBiiTEUGmhmJQYisuODF5PAdRazj2Qz2z7hGn8ku3Nc4ek4HurZunLhR9mCsjBhlpMaZaFbNi/62ex3W0rZ6uN3Zels3u5n32Rz+PghFOLCLNlLyoKysGiWY7vnu/bs6VOjrMdgoCyMzjbgVmIwGJ3leJ+yoCwMyp4xGCgLysJ0Wb28oCwoC8qCsqAsKAv/mO2M2VWYvQAHDxGsrQEHkAAAAABJRU5ErkJggg==";


	unsigned char * GetPixelAt(int w, int h);
	bool isColor(unsigned char pixel[], char color[]);
	bool isObstacle(unsigned char pixel[]);
	unsigned char * GetPixelAbove(int w, int h);
	unsigned char * GetPixelBelow(int w, int h);
	unsigned char * GetPixelOnRight(int w, int h);
	unsigned char * GetPixelOnLeft(int w, int h);

	unsigned int startPixel[2];
	void PlanPath();

	float raycast(int xDir, int yDir);

	//---------------------logic-------------------

	//start and end position of car relative to origin
	//float startPosition[2]{ -0.4,-0.4 }; //in units
	//float startRotation = 180; //in degrees

	std::vector<std::vector<unsigned int>> path;
	std::vector<std::vector<unsigned int>> knoten;
	bool isAccessible(int w, int h);
	bool isInPath(int w, int h);
	std::tuple<int, int, int> findNextPixel(int w, int h);


	//current:
	float currentPosition[2]{44.9, 10.4}; //in units
	float currentRotation = 180; //in degrees

	float carWidth = 1.65; //in units
	float carLength = 2; //in units

	//-------------------color palette-------------------
	char alertRed[4]{ (char)255,(char)0, (char)0, (char)255 };
	char startGreen[4]{ (char)76, (char)255, (char)0, (char)255 };
	char obstacleBlack[4]{ (char)0,(char)0,(char)0, (char)255 };

	//other
	void leftRotate(unsigned char* arr[], int d);
	void leftRotatebyOne(unsigned char* arr[], int n);
	void leftRotate(unsigned int* arr[], int d);
	void leftRotatebyOne(unsigned int* arr[], int n);
};

#endif