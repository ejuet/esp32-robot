#include "Arduino.h"
#include <MapSystem.h>
#include <tuple>
#include <vector>

#include "lodepng.h"
#include "base64.h"

//Auskommentieren wenn in arduino:
//#include "lodepng.cpp"
//#include "base64.cpp"

MapSystem::MapSystem() {
	testMode = true;

	if (currentPosition[0] == 0) {
		//currentPosition[0] = startPosition[0];
		//currentPosition[1] = startPosition[1];
	}

	//currentRotation = startRotation;
}

void MapSystem::loadMap() {

	//erstes funktionierendes testbild:
	//const char* s = "iVBORw0KGgoAAAANSUhEUgAAAGYAAABJCAMAAAD4+6OzAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAF9UExURf///wAAAP/+/v/z8//r6//9/f/y8v+0tP+Skv/l5f/f3/9wcP9FRf/AwP/c3P9lZf86Ov+8vP/d3f9oaP84OP+7u//m5v90dP8tLf+srP/5+f+Wlv8nJ/+Jif/09P+4uP9gYP/a2v/V1f9ZWf89Pf+/v//x8f+Cgv8pKf+env/7+/+np/8sLP95ef/s7P/Dw/9BQf9VVf/U1P/b2/9hYf+Hh/8mJv+Vlf+xsf8zM//g4P+hof/8/P/6+v9dXf/X1/9UVP8rK/+lpf+YmP9qav/S0v9NTf83N//e3v/4+P+Tk//h4f/39/z/++//6On/4Kz/icD/pcr/tMv/tdD/vNn/yeT/2O3/5vT/8Pv/+v7//tH/voX/UoD/S4H/S4L/TYb/U5D/YZz/c6r/h7j/msP/qsz/ttT/wt7/0eL/1uf/3fj/9c3/ucj/ssj/scP/q6j/g5n/bo//YIj/V4X/UYr/WZD/Ypb/apv/caP/fK3/irz/oN7/0Ov/4/j/9oNrg4UAAAAJcEhZcwAADsEAAA7BAbiRa+0AAAFpSURBVFhH7dZHUwJBEIbhcVFRVEyoqKgoGFDMmEXMGTNijhjBjDn8dnt35r7LWL0X+63ama+Kw3OgCIyxNHhMiBijKZb0DDExmUxrVraYmIwtJzdPTEzGnl9QKCYxRiNGImIkIkYiYiQiRqKiYkeJmJhMaZmzXOETk6modFVV84nJsBqHu5YvVKbO463nC5VpaGzyNWsLlVFa/K1t2kJlWHtHZ5c2cJnugPjk4DKWnt4+7c3BZZT+AY9dHbgMGwz4h4bhRmaCPueIDW5khoVGx8bhwmaCE65JuLAZNjXthROdgS8cONEZxToDJzrDZt1w4DNz83DgM4r6k4PPsAV4TGAW4TGBUf/cmMCoESMRMRIRIxExEhEjETES/S8mvBQW60/pMcsrq2u89Y3IZnRre0e8kFp6zO7e/gHv8Oj45DR2dn4Ruby6jsZT4/SYeOKGd3sXu394fEomn19e394/PhNf3z+GKMZ+Ab7oMELE9M7nAAAAAElFTkSuQmCC";

	//funktioniert auch:
	//const char* s = "iVBORw0KGgoAAAANSUhEUgAAAFYAAABVCAMAAADkHONrAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJUExURQAm/////wAAAN7popAAAAAJcEhZcwAADsAAAA7AAWrWiQkAAABTSURBVFhH7czRCYAwEECx1v2HNoJu0PsQXgbIWnvt8yZOBtvrsK99/nNqqaWWWmqppZZaaqmlllpqqaWWWmqppZZaaqmlllpq+Wl72NsOGGn3vgEHsB3JBdWEQAAAAABJRU5ErkJggg==";

	
	//decode base64 string to normal string
	std::vector<BYTE> png = base64_decode(mapFilebase64);

	if (testMode) {
		Serial.println("---This is the base64 code:---");
		Serial.println(mapFilebase64);

		Serial.println("---This is the png file: ---");
		for (int i = 0; i < png.size(); i++) {
			Serial.print((char)png[i]);
		}
		Serial.println("\n");

	}


	//decode png-file to vector<char> and set map, mapWidthPixels & mapHeightPixels
	decode(png);
	printMap();
	next();
}

//decodes png file to raw pixels
void MapSystem::decode(std::vector<unsigned char> png) {

	//--------load and decode-----------------

	std::vector<unsigned char> image; //the raw pixels
	unsigned int width, height;
	unsigned error = lodepng::decode(image, width, height, png);

	//if there's an error, display it
	if (error) {
		Serial.print("Decode error: ");
		Serial.println(error);
		return;
	}

	Serial.print("Map w: ");
	Serial.print(width);
	Serial.print(", Map h: ");
	Serial.println(height);

	if (mapWidthPixels != width && mapWidthPixels!=0) {
		Serial.println("Please enter the correct map width in MapSystem.h. Unexpected behaviour will occur.");
	}
	if (mapHeightPixels != height && mapWidthPixels != 0) {
		Serial.println("Please enter the correct map height in MapSystem.h. Unexpected behaviour will occur.");
	}


	float start = millis();
	/*
	//Produziert schiefes Bild:
	int i = 0;
	for (int w = 0; w < width; w++) {
		for (int h = 0; h < height; h++) {
			mapArr[w][h][0] = map[i];
			mapArr[w][h][1] = map[i + 1];
			mapArr[w][h][2] = map[i + 2];
			mapArr[w][h][3] = map[i + 3];
			i += 4;
		}
	}
	*/
	
	
	int w = 0;
	int h = 0;
	for (int i = 0; i < image.size(); i += 4) {

		mapArr[w][h][0] = image[i];
		mapArr[w][h][1] = image[i + 1];
		mapArr[w][h][2] = image[i + 2];
		mapArr[w][h][3] = image[i + 3];

		if (isColor(mapArr[w][h], startGreen)) {
			startPixel[0] = w;
			startPixel[1] = h;
			Serial.println("Start Pixel found!");
		}

		if (w == width - 1) {
			h++;
			w = 0;
		}
		else {
			w++;
		}
	}
	
	
	float time = millis()-start;

	if (testMode) {
		
		Serial.print("Making array took ");
		Serial.print(time);
		Serial.println(" milliseconds.");
	}


	
}

void MapSystem::printMap() {
	Serial.println("");

	for (int hei = 0; hei < mapHeightPixels; hei++) {
		for (int wi = 0; wi < mapWidthPixels; wi++) {


			int index=-1;
			for (int p = 0; p < path.size(); p++) {
				if (path[p][0] == wi && path[p][1] == hei) {
					index = p;
					break;
				}
			}

			if (index!=-1) {
				//Serial.print("[" + String(index)+ "]");
				Serial.print("[O]");
				/*
				int einer = index;
				while (einer >= 10) {
					einer = einer % int(pow(10, String(einer).length() - 1));
				}
					
				Serial.print("[" + String(einer) + "]");
				*/
			}
			else if (isObstacle(GetPixelAt(wi, hei))) {
				Serial.print("[X]");
			}
			else {
				Serial.print("[ ]");
			}
		}
		Serial.println("");
	}
}


bool MapSystem::isColor(unsigned char pixel[], char color[]) {
	for (int i = 0; i < 4; i++) {
		if (pixel[i] != color[i]) {
			return false;
		}
	}
	return true;
}

bool MapSystem::isObstacle(unsigned char pixel[]) {
	for (int i = 0; i < 3; i++) {
		if (pixel[i] == 255) {
			return false;
		}
	}
	return true;
}

unsigned char * MapSystem::GetPixelAt(int w, int h) {
	if (w < 0 | h < 0) { Serial.print("Error: Entered w or h value is below 0"); }
	return mapArr[w][h];
}
unsigned char * MapSystem::GetPixelAbove(int w, int h) {
	return GetPixelAt(w, h-1);
}
unsigned char * MapSystem::GetPixelBelow(int w, int h) {
	return GetPixelAt(w, h+1);
}
unsigned char * MapSystem::GetPixelOnRight(int w, int h) {
	return GetPixelAt(w+1, h);
}
unsigned char * MapSystem::GetPixelOnLeft(int w, int h) {
	return GetPixelAt(w - 1, h);
}

void MapSystem::PlanPath() {
	bool fertig = false;
	path = {}; //contains pixel Indices on path in order
	std::vector<unsigned int> aktuellesPixelIndex = { startPixel[0], startPixel[1] };

	Serial.print("startpixel: ");
	Serial.print(startPixel[0]);
	Serial.print(", ");
	Serial.println(startPixel[1]);

	path.clear();
	path.push_back(aktuellesPixelIndex);

	knoten.clear();
	int currentDirection = -1; //0-3, see for loop with j

	int i = 0;
	while (i<4000) {
		
		Serial.print("aktuelles Pixel: ");
		Serial.print(aktuellesPixelIndex[0]);
		Serial.print(", ");
		Serial.println(aktuellesPixelIndex[1]);
		

		int w = aktuellesPixelIndex[0];
		int h = aktuellesPixelIndex[1];
		
		/*
		unsigned char* nachbarPixel[4] = {  GetPixelAbove(w, h), GetPixelOnLeft(w, h),  GetPixelBelow(w, h), GetPixelOnRight(w, h) };

		#pragma region Nachbar Pixel Indexe
		unsigned char a[2] = { w, h - 1 };
		unsigned char b[2] = { w - 1, h };
		unsigned char c[2] = { w, h + 1 };
		unsigned char d[2] = { w + 1, h };
		#pragma endregion

		unsigned char* nachbarPixelIndex[4] = { a, b, c, d };

		//rotieren
		int rotation = 3;
		leftRotate(nachbarPixel, rotation);
		leftRotate(nachbarPixelIndex, rotation);

		unsigned char* nextPixel = NULL;
		int j = 0;

		for (j = 0; j < 4; j=j+1) {
			unsigned char* testPixel = nachbarPixel[j];
			unsigned char* testPixelIndex = nachbarPixelIndex[j];

			Serial.print("Versuch ");
			Serial.println(j);

			
			if (isAccessible(testPixelIndex[0], testPixelIndex[1])) {

				nextPixel = testPixelIndex;

				break;
			}

		}
		*/
		
		

		auto nPixel = findNextPixel(w, h);
		int nextPixelX = std::get<0>(nPixel);
		int nextPixelY = std::get<1>(nPixel);
		int j = std::get<2>(nPixel);
		
		if (j!=-1) {
			/*
			Serial.print("j: ");
			Serial.println(j);

			Serial.print("Next Pix: ");
			Serial.print(nextPixelX);
			Serial.print(", ");
			Serial.println(nextPixelY);
			*/

			if (currentDirection != j) {
				knoten.push_back(aktuellesPixelIndex);
			}

			aktuellesPixelIndex[0] = nextPixelX;
			aktuellesPixelIndex[1] = nextPixelY;

			path.push_back(aktuellesPixelIndex);

			/*
			Serial.print("---Added Pixel to path: ");
			Serial.print(aktuellesPixelIndex[0]);
			Serial.print(", ");
			Serial.println(aktuellesPixelIndex[1]);
			*/

			currentDirection = j;
		}
		else {
			bool nGefunden = false;

			for (int pathInd = 0; pathInd <path.size(); pathInd += 1) { // gehe alle pixel auf pfad durch

				// betrachte nachbarn fuer alle diese pixel
				/*
				Serial.print("try: ");
				Serial.print(path[pathInd][0]);
				Serial.print(", ");
				Serial.println(path[pathInd][1]);
				*/

				auto nachbarPixel = findNextPixel(path[pathInd][0], path[pathInd][1]); 
				int nachbarPixelX = std::get<0>(nPixel);
				int nachbarPixelY = std::get<1>(nPixel);

				//wenn pixel auf pfad einen accessible nachbarn hat:
				if (std::get<2>(nachbarPixel) != -1) {
					aktuellesPixelIndex[0] = path[pathInd][0];
					aktuellesPixelIndex[1] = path[pathInd][1];

					//Serial.println("Pixel gefunden");
					nGefunden = true;

					break;
				}
			}

			if (!nGefunden) {
				Serial.println("Keine weiteren Pixel gefunden, Programm eventuell fertig.");
				break;
			}
		}

		

		i++;
	}
}


std::tuple<int, int, int> MapSystem::findNextPixel(int w, int h) {
	/*
	Serial.print("W: ");
	Serial.print(w);
	Serial.print(", H: ");
	Serial.println(h);
	*/

	unsigned char* nextPixel = NULL;
	int j = -1;

#pragma region Gedoens
	unsigned char* nachbarPixel[4] = { GetPixelAbove(w, h), GetPixelOnLeft(w, h),  GetPixelBelow(w, h), GetPixelOnRight(w, h) };

#pragma region Nachbar Pixel Indexe
	unsigned char a[2] = { w, h - 1 };
	unsigned char b[2] = { w - 1, h };
	unsigned char c[2] = { w, h + 1 };
	unsigned char d[2] = { w + 1, h };
#pragma endregion

	unsigned char* nachbarPixelIndex[4] = { a, b, c, d };

	//rotieren
	int rotation = 3;
	leftRotate(nachbarPixel, rotation);
	leftRotate(nachbarPixelIndex, rotation);
#pragma endregion

	

	for (j = 0; j < 4; j = j + 1) {
		unsigned char* testPixel = nachbarPixel[j];
		unsigned char* testPixelIndex = nachbarPixelIndex[j];

		/*
		Serial.print("Versuch ");
		Serial.println(j);

		Serial.print("Testpixel W: ");
		Serial.print(testPixelIndex[0]);
		Serial.print(", H: ");
		Serial.println(testPixelIndex[1]);
		*/

		if (isAccessible(testPixelIndex[0], testPixelIndex[1])) {

			nextPixel = testPixelIndex;

			break;
		}

	}

	if (nextPixel != NULL) {
		/*
		Serial.print("Next pixel W: ");
		Serial.print(nextPixel[0]);
		Serial.print(", H: ");
		Serial.println(nextPixel[1]);
		*/
	}
	else {
		auto r = std::make_tuple(-1, -1, -1);
		return r;
	}


	auto f = std::make_tuple((int)nextPixel[0], (int)nextPixel[1], j);
	int te = (int)std::get<0>(f);
	/*
	Serial.print("Test: ");
	Serial.println(te);
	*/

	return f;
}

bool MapSystem::isInPath(int w, int h) {
	for (int p = 0; p < path.size(); p++) {
		if (path[p][0] == w && path[p][1] == h) {
			/*
			Serial.print("Issue: ");
			Serial.print(testPixelIndex[0]);
			Serial.print(", ");
			Serial.print(testPixelIndex[1]);
			Serial.println(" is in Path, wont work");
			*/
			return true;
		}
	}
}

bool MapSystem::isAccessible(int w, int h) {
	Serial.print("W: ");
	Serial.print(w);
	Serial.println("H: ");
	Serial.print(h);
	return !isObstacle(GetPixelAt(w, h)) && !isInPath(w, h);
}

/*Function to left Rotate arr[] of
  size n by 1*/
void MapSystem::leftRotatebyOne(unsigned char* arr[], int n)
{
	unsigned char* temp = arr[0], i;
	for (i = 0; i < n - 1; i++)
		arr[i] = arr[i + 1];

	arr[n - 1] = temp;
}

/*Function to left rotate arr[] of size n by d*/
void MapSystem::leftRotate(unsigned char* arr[], int d)
{
	for (int i = 0; i < d; i++)
		leftRotatebyOne(arr,sizeof(arr));
}

/*Function to left Rotate arr[] of
  size n by 1*/
void MapSystem::leftRotatebyOne(unsigned int* arr[], int n)
{
	unsigned int* temp = arr[0], i;
	for (i = 0; i < n - 1; i++)
		arr[i] = arr[i + 1];

	arr[n - 1] = temp;
}

/*Function to left rotate arr[] of size n by d*/
void MapSystem::leftRotate(unsigned int* arr[], int d)
{
	for (int i = 0; i < d; i++)
		leftRotatebyOne(arr, sizeof(arr));
}

void MapSystem::next() {

	// Test Raycast
	//is currently working
	/*
	float diste = raycast(-1, 0);
	Serial.print("raycast to left: distance is");
	Serial.println(diste);

	diste = raycast(1, 0);
	Serial.print("raycast to right: distance is");
	Serial.println(diste);

	diste = raycast(0, -1);
	Serial.print("raycast to top: distance is ");
	Serial.println(diste);

	diste = raycast(0, 1);
	Serial.print("raycast to bottom: distance is ");
	Serial.println(diste);

	diste = raycast(1, 1);
	Serial.print("raycast to bottom right: distance is ");
	Serial.println(diste);

	diste = raycast(-1, 1);
	Serial.print("raycast to bottom left: distance is ");
	Serial.println(diste);
	*/


	PlanPath();
	printMap();
}

//------------------Raycast on Map------------------
//find out where next black pixels are relative to car
//expects car to face the direction of angle param
//returns distance to the found pixel
//return value: in units

//yDir<0: raycast geht nach oben (auf karte)
//yDir>0: raycast geht nach unten (auf karte)
//xDir>0: raycast geht nach rechts (auf karte)
//xDir<0: raycast geht nach links (auf karte)
//mögliche werte für beide: 0, -1, 1;
float MapSystem::raycast(int xDir, int yDir) {

	//Position runden: Nachkommastellen werden erstmal ignoriert
	float roundedPos[2]{ round(currentPosition[0]), round(currentPosition[1]) };

	Serial.print("Rounded pos:");
	Serial.print(roundedPos[0]);
	Serial.print(", ");
	Serial.println(roundedPos[1]);

	int x = roundedPos[0];
	int y = roundedPos[1];

	float dist = 0;
	float distanceToAdd = 1;

	

	while (y < mapHeightPixels && x < mapWidthPixels && y >= 0 && x >= 0) { //while aktuelle position ist noch auf karte

		//if (x != currentPosition[0] | y != currentPosition[1]) { //skip first pixel

		//Ueberpruefen, ob Hindernis getroffen
		if (isColor(GetPixelAt(x, y), obstacleBlack)) {

			//wenn wir noch keinen schritt gemacht haben, steht roboter auf hindernis
			if (dist == 0) {
				Serial.println("Start of raycast is on obstacle. was that intended?");
				return 0;
			}

			//Hindernis getroffen, abbrechen
			break;
		}

		//aktuelle distanz aktualisieren
		dist = dist + distanceToAdd;

		if (xDir > 0) {
			x++;
		}
		else if (xDir < 0) {
			x--;
		}

		if (yDir > 0) {
			y++;
		}
		else if (yDir < 0) {
			y--;
		}


	}

	Serial.print("Calculated Distance is: ");
	Serial.println(dist);

	if (yDir != 0 && xDir == 0) {
		Serial.print("Umgerechnet: ");
		float nDist = dist + yDir * ((roundedPos[1] - yDir * 0.5) - currentPosition[1]);
		Serial.println(nDist);
	}
	else if (xDir != 0 && yDir == 0) {
		Serial.print("Umgerechnet: ");
		float nDist = dist + xDir * ((roundedPos[0] - xDir * 0.5) - currentPosition[0]);
		Serial.println(nDist);
	}

	
	return dist;
}

