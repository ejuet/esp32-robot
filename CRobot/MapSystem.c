//
// Created by li on 25.01.2022.
//

#include "MapSystem.h"
#include <stdio.h>
#include <stdlib.h>
#include "lodepng.h"
#include "PriorityQueue.h"

//Structs:

struct PixelCoordinates{
    int row;
    int column;
};
typedef struct PixelCoordinates PixelCoordinates;

struct PixelColor{
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};
typedef struct PixelColor PixelColor;

//Variablen:

unsigned char* map_image;
unsigned int width, height;
PixelCoordinates startPixel;
struct PixelColor green = {76, 255, 0, 255};
struct PixelColor black = {0, 0, 0, 255};

//Methoden:

enum direction; typedef enum direction direction;
void MarkPixelAsVisited(const PixelCoordinates *current, int version, direction currentDirection);
void MarkPixelAsVisited2(int row, int column, int version, direction currentDirection);

void printPixel(PixelColor* p){
    printf("[R: %i, G:%i, B:%i, A:%i]\n", p->r, p->g, p->b, p->a);
}

PixelCoordinates* getPixelCoordinates( int row, int column){
    PixelCoordinates* r = malloc(sizeof( PixelCoordinates));
    r->row = row;
    r->column = column;
    return  r;
}


void printCoordinates(PixelCoordinates * p){
    printf("[Row: %i; Column: %i]\n", p->row, p->column);
}


void loadImage(const char* filename) {
    unsigned error;
    unsigned char* image = 0;

    error = lodepng_decode32_file(&image, &width, &height, filename);
    if(error) printf("error %u: %s\n", error, lodepng_error_text(error));

    map_image = image;

}



PixelColor* getPixel(int column, int row){

    PixelColor* p = malloc(sizeof(PixelColor));
    unsigned int pos = row * width * 4 + column * 4;
    p->r = map_image[pos];
    p->g = map_image[pos +1];
    p->b = map_image[pos +2];
    p->a = map_image[pos +3];
    return p;
}

unsigned char samePixelColor_1(PixelColor* x, PixelColor* y){
    return (
    x->r == y->r &&
    x->g == y->g &&
    x->b == y->b &&
    x->a == y->a );
}

unsigned char samePixelColor_2(unsigned int a_column, unsigned int a_row,  PixelColor* y){
    unsigned int pos = a_row*width*4 + a_column*4;

    return (
    map_image[pos+0] == y->r &&
    map_image[pos+1] == y->g &&
    map_image[pos+2] == y->b &&
    map_image[pos+3] == y->a);

}

unsigned char* pixelsVisited;

void printImage(){
    printf("         ");
    for(int i=0; i< width; i++) {
        printf("[%i]", i / 10);
    }
    printf("\n         ");
    for(int i=0; i< width; i++){
        printf("[%i]", i%10);

    }
    for(int i = 0; i< height; i++){ // rw
        printf("\nZeile %i: ", i % 10);
        for(int j = 0; j<width; j++){ //column
            char* c = " ";
            if(samePixelColor_2(j, i, &black)){
                c="X";
            }
            if(pixelsVisited!=NULL && pixelsVisited[i*width+j]==1){
                c="E";
            }
            printf("[%s]", c);
        }
    }
    printf("\n");
}

void FindGreenPixel(){
    for(int i = 0; i<width; i++){
        for(int j = 0; j<height; j++){
            if(samePixelColor_2(i, j, &green)){
                startPixel.row = j;
                startPixel.column = i;
                return;
            }
        }
    }
}

unsigned char pixelIsWall(int column, int row){
    //unsigned int pos = row*width*4 + column*4;
    return samePixelColor_2(column, row, &black);
}

//TSP solution

unsigned int getDistance( int a_column, int a_row, int b_column, int b_row){
    return abs(a_column-b_column) + abs(a_row-b_row);
}

//Dijkstra
/*
void getClosestPixel(PixelCoordinates* pixel, PixelCoordinates* out_closestPixel, unsigned char* out_reachablePixelFound, unsigned char* pixelsVisited){
    out_reachablePixelFound = 0;
    unsigned char* weigths = malloc(sizeof(unsigned char)*width*height);
    priorityQueue* x = createPriorityQueue();
    insert(x, pixel, 0);
    while(!isEmpty(x)) {
        PixelCoordinates *current = front(x);
        pixelsVisited[current->column + current->row * 4] = 1;

        //TODO: Kantengewichte for those four pixels:
        // Some Pixels should maybe be chosen over others (e.g. closer to a wall etc)
        // Currently, they are adressed in a random order:
        //

        PixelCoordinates *neighbours = malloc(sizeof(PixelCoordinates) * 4);

        neighbours[0] = *getPixelCoordinates(current->row + 1, current->column);
        neighbours[1] = *getPixelCoordinates(current->row - 1, current->column);
        neighbours[2] = *getPixelCoordinates(current->row, current->column + 1);
        neighbours[3] = *getPixelCoordinates(current->row, current->column - 1);

        //For all neighbours:
        for (int i = 0; i < 4; i++) {
            if (neighbours[i].row >= 0 && neighbours[i].column >= 0 && neighbours[i].row < height &&
                neighbours[i].column < width) {
                PixelCoordinates neighbour = neighbours[i];
                if (!pixelIsWall(neighbour.column, neighbour.row)) {
                    printf("\n%i, %i is not wall\n",  neighbour.column, neighbour.row);
                    if (!pixelsVisited[neighbour.column + neighbour.row * 4]) {
                        printf(" and is not visitied\n");
                        insert(x, &neighbour, 0);
                        pixelsVisited[neighbour.column + neighbour.row * 4] = 1;
                    }
                }

            }
            printf("Queue: ");
            print(x);
            //free(neighbours);

        }
        dequeue(x);
    }
        //For all 4 direct neighbour pixels of current:
            //if neighbour pixel is not wall:
                //if neighbour pixel is not marked:

}
*/

//Version 1
//produces weird output where robot jumps over a wall
/*
void getClosestPixel(PixelCoordinates* pixel, PixelCoordinates* out_closestPixel, unsigned char* out_reachablePixelFound, unsigned char* pixelsVisited){
    *out_reachablePixelFound = 0;
    //unsigned char* weigths = malloc(sizeof(unsigned char)*width*height);
    priorityQueue* pixelsToVisit = createPriorityQueue();
    insert(pixelsToVisit, pixel, 0);

    unsigned char* pixelsChecked = calloc(width*height, sizeof(unsigned char));

    //while there are still pixels left to visit
    while(!isEmpty(pixelsToVisit)) {

        //get first pixel in queue
        PixelCoordinates *current = front(pixelsToVisit);
        if(current->column>=width | current->row>=height){
            printf("Koordinaten sind komisch: ");
            printCoordinates(current);
            return;
        }

        //mark pixel as visited
        pixelsVisited[current->column + current->row * 4] = 1;


        //For all neighbours of this pixel:

        PixelCoordinates *neighbours = calloc(4, sizeof(PixelCoordinates));

        neighbours[0] = *getPixelCoordinates(current->row + 1, current->column);
        neighbours[1] = *getPixelCoordinates(current->row - 1, current->column);
        neighbours[2] = *getPixelCoordinates(current->row, current->column + 1);
        neighbours[3] = *getPixelCoordinates(current->row, current->column - 1);

        int chosenNeighbour = -1;
        for (int i = 0; i < 4; i++) {
            printf("\nChecking Neighbour ");
            printCoordinates(&neighbours[i]);

            //-------------If neighbour is not wall:

            if (neighbours[i].row >= 0 && neighbours[i].column >= 0 && neighbours[i].row < height &&
                neighbours[i].column < width) {
                PixelCoordinates neighbour = neighbours[i];

                //printf("Pixel Checked: %i", pixelsChecked[neighbour.row*width+neighbour.column] );

                if (!pixelIsWall(neighbour.column, neighbour.row) && !pixelsChecked[neighbour.row*width+neighbour.column]) {
                    //printf("\n%i, %i is not wall ",  neighbour.column, neighbour.row);


                    pixelsChecked[neighbour.row*width+neighbour.column] = 1;


                    //-----------If Pixel was not already visited by robot:
                    if (!pixelsVisited[neighbour.column + neighbour.row * 4]) {
                        //printf(" and is not visited\n");
                        chosenNeighbour = i;
                        break;
                    }
                    else{
                        //printf(" and was already visited, but we might drive over it again\n");
                        insert(pixelsToVisit, &neighbour, -1);
                    }
                }


            }
            //printf("Queue: ");
            //print(pixelsToVisit);

        }

        if(chosenNeighbour!=-1){
            //return with correct out values:
            PixelCoordinates ret = neighbours[chosenNeighbour];
            out_closestPixel->row = ret.row;
            out_closestPixel->column = ret.column;

            *out_reachablePixelFound = 1;

            //pixelsVisited[out_closestPixel->column + out_closestPixel->row * 4] = 1;

            free(neighbours);
            break;
        }
        free(neighbours);


        dequeue(pixelsToVisit);
    }

    //free stuff:
    free(pixelsChecked);
    free(pixelsToVisit);

}
*/

void printtt(void* ob){
    printCoordinates((PixelCoordinates*)ob);
}

enum direction{
    up = -1,
    down = 1,
    right = 2,
    left = -2
};


int robotWidth = 2;
int robotLength = 4;


static int debug = 0;

void getClosestPixel(PixelCoordinates* pixel, PixelCoordinates* out_closestPixel, unsigned char* out_reachablePixelFound,
                     unsigned char* pixelsVisited, priorityQueue* out_wayToClosestPixel,
                     unsigned int* out_wayLength,
                     int version, direction currentRotation, direction* out_newRotation){
    *out_reachablePixelFound = 0;

    priorityQueue* queue = createPriorityQueue();

    //Füge Startknoten in Schlange ein
    insert(queue, pixel, 0);


    unsigned char* knotenMarkierungen = calloc(width * height, sizeof(unsigned char));
    unsigned int* predecessors = calloc(width * height, sizeof(unsigned int));


    //Markiere startknoten
    knotenMarkierungen[pixel->row*width+pixel->column] = 1;

    /*TODO:
     * - decide wether parameter currentrotation is even necessaey
     * -if not, remove
     * -if yes:
     *  - save currentRotation in local variable
     *  - decide wether pixel is adressable or not
     */

    //while there are still pixels left to visit
    while(!isEmpty(queue)) {

        //printf("Queue ausgeben: ");
        //foreachNode(queue, &printtt);

        //get first pixel in queue
        PixelCoordinates *current = front(queue);
        dequeue(queue);


        //printf("Akt. Pix. in Suchmethode ist jetzt ");
        //printCoordinates(current);

        //mark pixel as visited
        //pixelsVisited[current->column + current->row * 4] = 1;


        //For all neighbours of this pixel:

        PixelCoordinates *neighbours = calloc(4, sizeof(PixelCoordinates));


        neighbours[0] = *getPixelCoordinates(current->row + 1, current->column); //below
        neighbours[1] = *getPixelCoordinates(current->row - 1, current->column); //above
        neighbours[2] = *getPixelCoordinates(current->row, current->column + 1); //right
        neighbours[3] = *getPixelCoordinates(current->row, current->column - 1); //left



        if(version==1){
            //TODO: hier right und left anpassen, wenn roboter sich vertikal bewegt (weil er dann ja wenden müsste und anderes pixel nimmt)
            //aber ergibt das sinn? weil werden dann alle pixel erreicht?
            //oder irgendwie über prioritäten/ knotengewichte A* lösen?
            if(currentRotation==down){
                //adjust left pixel
                neighbours[3] = *getPixelCoordinates(current->row+robotWidth -1, current->column-robotWidth);
                //right pixel is correct
            }
            else if(currentRotation==up){
                //adjust right pixel
                neighbours[2] = *getPixelCoordinates(current->row-(robotWidth -1), current->column+robotWidth);
                //left pixel is correct
            }
            else if(currentRotation==right){
                //adjust bottom pixel
                neighbours[0] = *getPixelCoordinates(current->row+robotWidth, current->column+(robotWidth-1));
                //top pixel is correct
            }
            else if(currentRotation==left){
                //adjust top pixel
                neighbours[1] = *getPixelCoordinates(current->row-robotWidth, current->column-(robotWidth-1));
                //bottom pixel is correct

            }
        }

        //for all 4 neighbours
        for (int i = 0; i < 4; i++) {

            //if version = 0, every neighbour is equally good for us
            int neighbour = i;

            if(version==1){
                //choose better neighbour:
                if(currentRotation == down){
                    //nix machen, reihenfolge im array passt für currentrotation == down
                }
                else if(currentRotation==up){
                    if(i==0){
                        neighbour = 1;
                    }
                    else if(i==1){
                        neighbour = 0;
                    }
                }
                else if(currentRotation==left){
                    if(i==0){
                        neighbour = 3;
                    }
                    else if(i==1){
                        neighbour = 2;
                    }
                    else if(i>1){
                        neighbour = i-2;
                    }

                }
                else if(currentRotation==right){
                    if(i==0){
                        neighbour = 2;
                    }
                    else if(i==1){
                        neighbour = 3;
                    }
                    else if(i>1){
                        neighbour = i-2;
                    }
                }
            }

            //adjust current rotation according to chosen neighbour:
            direction actualCurrentRotation = currentRotation;
            if(neighbour==0 && currentRotation!=up){
                currentRotation = down;
            }
            else if(neighbour==1 && currentRotation!=down){
                currentRotation = up;
            }
            else if(neighbour==2  && currentRotation!=left){
                currentRotation = right;
            }
            else if(neighbour==3 && currentRotation!=right){
                currentRotation = left;
            }

            if(debug){
                //printf("%d / 4 : Checking Neighbour with direction %d: ", neighbour, currentRotation);
                //printCoordinates(&neighbours[neighbour]);
            }

            if (neighbours[neighbour].row >= 0 && neighbours[neighbour].column >= 0 && neighbours[neighbour].row < height && neighbours[neighbour].column < width) {

                //for all pixels in robot size: check if pixel is wall
                int youCanGoThere = 1;
                if(version==1){
                    int column = neighbours[neighbour].column;
                    int row = neighbours[neighbour].row;

                    //TODO A
                    int columnToMark = column;
                    while(columnToMark >= 0 && columnToMark < width){

                        int rowToMark = row;
                        while( rowToMark >= 0 && rowToMark < height){

                            //pixelsVisited[rowToMark*width+columnToMark] = 1;
                            if(pixelIsWall(columnToMark, rowToMark)){
                                youCanGoThere = 0;
                                break;
                            }

                            if(currentRotation == down | currentRotation == right){
                                rowToMark++;
                            }
                            else{
                                rowToMark--;
                            }

                            if(currentRotation == down && rowToMark >= row + robotLength){
                                break;
                            }
                            else if(currentRotation == up && rowToMark <= row - robotLength){
                                break;
                            }
                            else if(currentRotation == left && rowToMark <= row - robotWidth){
                                break;
                            }
                            else if(currentRotation == right && rowToMark >= row + robotWidth){
                                break;
                            }
                        }

                        //Update columnToMark
                        if(currentRotation == down){
                            columnToMark--;
                            if(columnToMark <= column-robotWidth){
                                break;
                            }
                        }
                        else if(currentRotation == up){
                            columnToMark++;
                            if(columnToMark >= column+robotWidth){
                                break;
                            }
                        }
                        else if(currentRotation == left){
                            columnToMark--;
                            if(columnToMark <= column-robotLength){
                                break;
                            }
                        }
                        else if(currentRotation == right){
                            columnToMark++;
                            if(columnToMark >= column+robotLength){
                                break;
                            }
                        }
                    }


                }

                //if pixel is not wall
                if (!pixelIsWall(neighbours[neighbour].column, neighbours[neighbour].row)
                &&(youCanGoThere)
                ) {

                    if(version==1){
                    }

                    //Wenn Knoten nicht markiert ist,
                    if(!knotenMarkierungen[neighbours[neighbour].row * width + neighbours[neighbour].column]){
                        //Markiere ihn
                        knotenMarkierungen[neighbours[neighbour].row * width + neighbours[neighbour].column] = 1;

                        //Füge ihn in Schlange ein

                        PixelCoordinates* einfg = malloc(sizeof(PixelCoordinates));
                        memcpy(einfg, &neighbours[neighbour], sizeof(PixelCoordinates));
                        insert(queue, einfg, -1);
                        /*
                        printf("Queue ausgeben: ");
                        foreachNode(queue, &printtt);
                         */
                        predecessors[neighbours[neighbour].row * width + neighbours[neighbour].column] = current->row * width + current->column;
                    }


                    /*
                    printf("Predecessor of ");
                    printCoordinates(&neighbours[neighbour]);
                    printf(" is ");
                    printCoordinates(current);
        */

                    //Abbruchkriterium Breitensuche

                    //-----------If Pixel was not already visited by robot:
                    int alreadyVisited = pixelsVisited[neighbours[neighbour].column + neighbours[neighbour].row * width];

                    if(version==1){

                        //TODO C
                        int column = neighbours[neighbour].column;
                        int row = neighbours[neighbour].row;

                        int columnToMark = column;
                        while(columnToMark >= 0 && columnToMark < width){

                            int rowToMark = row;
                            while( rowToMark >= 0 && rowToMark < height){

                                //pixelsVisited[rowToMark*width+columnToMark] = 1;
                                if(!pixelsVisited[rowToMark*width+columnToMark]){
                                    alreadyVisited = 0;
                                }

                                if(currentRotation == down | currentRotation == right){
                                    rowToMark++;
                                }
                                else{
                                    rowToMark--;
                                }

                                if(currentRotation == down && rowToMark >= row + robotLength){
                                    break;
                                }
                                else if(currentRotation == up && rowToMark <= row - robotLength){
                                    break;
                                }
                                else if(currentRotation == left && rowToMark <= row - robotWidth){
                                    break;
                                }
                                else if(currentRotation == right && rowToMark >= row + robotWidth){
                                    break;
                                }
                            }

                            //Update columnToMark
                            if(currentRotation == down){
                                columnToMark--;
                                if(columnToMark <= column-robotWidth){
                                    break;
                                }
                            }
                            else if(currentRotation == up){
                                columnToMark++;
                                if(columnToMark >= column+robotWidth){
                                    break;
                                }
                            }
                            else if(currentRotation == left){
                                columnToMark--;
                                if(columnToMark <= column-robotLength){
                                    break;
                                }
                            }
                            else if(currentRotation == right){
                                columnToMark++;
                                if(columnToMark >= column+robotLength){
                                    break;
                                }
                            }
                        }

                    }


                    //-----------If Pixel was not already visited by robot:
                    if (!alreadyVisited) {

                        //printf("%neighbour %neighbour was not visited by robot yet!\n", neighbour.column, neighbour.row);
                        out_closestPixel->row = neighbours[neighbour].row;
                        out_closestPixel->column = neighbours[neighbour].column;

                        *out_reachablePixelFound = 1;

                        //Reconstruct way robot has to drive:

                        int predecessor = current->row * width + current->column;

                        //Prepare way to next Pixel
                        //While predecessor is not the pixel where the robot is currently standing
                        int waypoint_count = 0;
                        while(predecessor != (pixel->row * width + pixel->column)){

                            //insert waypoint in queue
                            //illegaly using int instead of pointer to int
                            insert(out_wayToClosestPixel, (void*)predecessor, waypoint_count);

                            predecessor = predecessors[predecessor];
                            waypoint_count++;
                        }

                        *out_wayLength = waypoint_count;
                        *out_newRotation = currentRotation;



                        //Free Stuff before returning

                        free(neighbours);
                        free(knotenMarkierungen);
                        free(queue);
                        free(predecessors);

                        return;
                    }
                    else{
                        //printf(" and was already visited, but we might drive over it again\n");
                    }

                }


            }
            //printf("Queue: ");
            //print(queue);

            currentRotation = actualCurrentRotation;
        }


        free(neighbours);


    }

    //free stuff:

    free(knotenMarkierungen);
    free(queue);
    free(predecessors);

}




direction initialRotation = down;

priorityQueue* path;
//index: step nr x
//value: pixel index on map


void CalculatePath(int version){

    unsigned char done = 0;

    free(pixelsVisited);
    pixelsVisited = calloc(width* height, sizeof(unsigned char));
    //path = calloc(width* height, sizeof(unsigned int));
    path = createPriorityQueue();

    PixelCoordinates current = {startPixel.row, startPixel.column};
    direction currentDirection = initialRotation;

    int i = 0;

    int unitsToDrive = 0;

    //version 1:
    int drivingForward = 1;

    //TODO: Hier ist die while schleife
    while(!done && i<200){ //35 für erste drehung

        /*
        printf("Current Pixel: ");
        printCoordinates(&current);
        printf("Robot initialRotation: %i\n\n", initialRotation);
*/

        //Mark Pixel as
        MarkPixelAsVisited(&current, version, currentDirection);


        //we use queue in an illegal way: instead of pointer to int we insert int directly
        insert(path, current.row*width + current.column, 0);
        //path[i] = current->row*width + current->column;


        //Find closest unvisited Pixel
        unsigned char reachablePixelFound = 0;
        PixelCoordinates nPixel = {7, 7};
        priorityQueue* way = createPriorityQueue();
        unsigned int waypoint_count = 0;

        direction nRotation = down;
        getClosestPixel(&current, &nPixel, &reachablePixelFound, pixelsVisited, way, &waypoint_count,
                        version, currentDirection, &nRotation);

        //create commands
        int drivingForwardAndPixelIsBehindUs = currentDirection<0 && (current.row>nPixel.row | current.column>nPixel.column) && drivingForward
        | currentDirection>0 && (current.row<nPixel.row | current.column<nPixel.column) && drivingForward;

        int drivingBackwardsAndPixelIsInFrontOfUs = 0;

        if(currentDirection!=nRotation
        | (version==1 && (drivingBackwardsAndPixelIsInFrontOfUs | drivingBackwardsAndPixelIsInFrontOfUs))){
            if(drivingForwardAndPixelIsBehindUs && currentDirection==nRotation){
                printf("Change direction from forward to backward\n");
            }
            if(waypoint_count>0){
                printf("Waypoint count is %d\n", waypoint_count);
            }
            char* fw = drivingForward ? "forward" : "backward";
            printf("Command: Drive %d units %s to pixel %d, %d, then turn to direction %d.\n", unitsToDrive, fw, current.row, current.column, nRotation);
            unitsToDrive = 1;
        }
        else{
            unitsToDrive++;
        }



        currentDirection = nRotation;
        if(debug) printf("Direction: %d\n", currentDirection);

        if(reachablePixelFound==1){ //new Pixel found
            //Rotation aktualisieren

            if(debug){
                printf("Waypoint %d: ", i);
                printCoordinates(&nPixel);
            }


            //if new pixel is not directly next to current pixel, we need to add the way to the new pixel to our path:
            if(version==0){
                if(waypoint_count!=0){
                    PixelCoordinates lastWaypoint = {current.row, current.column};
                    while(!isEmpty(way)){
                        int waypoint = front(way);
                        //printf("Wert:  Column %i, Row %i\n", waypoint%width, (waypoint-(waypoint%width))/width);
                        insert(path, waypoint, 0);
                        dequeue(way);

                        int waypoint_col = waypoint%width;
                        int waypoint_row = (waypoint-(waypoint%width))/width;

                        /*
                        if(version==1){
                            //calculate currentDirection

                            if(waypoint_col>lastWaypoint.column){
                                currentDirection = right;
                            }
                            else if(waypoint_col<lastWaypoint.column){
                                currentDirection = left;
                            }
                            else if(waypoint_row<lastWaypoint.row){
                                currentDirection = up;
                            }
                            else if(waypoint_row>lastWaypoint.row){
                                currentDirection = down;
                            }


                        }

                        */
                        if(version==1){//mark waypoint as visited:
                            MarkPixelAsVisited2(waypoint_row, waypoint_col,version, currentDirection);
                        }


                        lastWaypoint.row = waypoint_row;
                        lastWaypoint.column = waypoint_col;
                    }
                }

            }

            //Update current pixel:
            current.row = nPixel.row;
            current.column = nPixel.column;


            deletePriorityQueue(way);

        }
        else{ //No Pixels left
            done = 1;
        }
        i++;
    }
    printf("Calculating path done in %i steps.\n", i );
}


void MarkPixelAsVisited(const PixelCoordinates *current, int version, direction currentRotation) {
    MarkPixelAsVisited2(current->row, current->column, version, currentRotation);
}

void MarkPixelAsVisited2(int row, int column, int version, direction currentRotation){
    if(pixelsVisited==NULL){
        pixelsVisited = calloc(width*height, sizeof(unsigned char));
    }
    pixelsVisited[row * width + column] = 1;


    if(version==1){
        //Mark all pixels in Robot size as visited

        /*TODO: simplify if-statements*/
        int columnToMark = column;
        //TODO B
        while(columnToMark >= 0 && columnToMark < width){

            int rowToMark = row;
            while( rowToMark >= 0 && rowToMark < height){

                pixelsVisited[rowToMark*width+columnToMark] = 1;

                if(pixelIsWall(columnToMark, rowToMark)){
                    printf("Achtung! Pixel &d, %d soll markiert werden, ist aber eigentlich nicht befahrbar!\n");
                }

                if(currentRotation == down | currentRotation == right){
                    rowToMark++;
                }
                else{
                    rowToMark--;
                }

                if(currentRotation == down && rowToMark >= row + robotLength){
                    break;
                }
                else if(currentRotation == up && rowToMark <= row - robotLength){
                    break;
                }
                else if(currentRotation == left && rowToMark <= row - robotWidth){
                    break;
                }
                else if(currentRotation == right && rowToMark >= row + robotWidth){
                    break;
                }
            }

            //Update columnToMark
            if(currentRotation == down){
                columnToMark--;
                if(columnToMark <= column-robotWidth){
                    break;
                }
            }
            else if(currentRotation == up){
                columnToMark++;
                if(columnToMark >= column+robotWidth){
                    break;
                }
            }
            else if(currentRotation == left){
                columnToMark--;
                if(columnToMark <= column-robotLength){
                    break;
                }
            }
            else if(currentRotation == right){
                columnToMark++;
                if(columnToMark >= column+robotLength){
                    break;
                }
            }
        }

    }
};

void printPixelFromInt(void* obj){
    int currentPixel = (int)(obj); //looks weird but is correct: inserted int instead of int*
    printf("Column %i, Row %i\n", currentPixel % width, (currentPixel - (currentPixel % width)) / width);

}

void printPath(){
    foreachNode(path, &printPixelFromInt);
}
/*
void printPath(){
    int i=0;

    int pred = -1;
    while(!isEmpty(path)){
        int currentPixel = (int)((int*)front(path)); //looks weird but is correct: inserted int instead of int*
        printf("Pixel %i: Column %i, Row %i\n", i, currentPixel % width, (currentPixel - (currentPixel % width)) / width);

        if(pred!=-1 && !(currentPixel % width == pred%width ^ (currentPixel - (currentPixel % width)) / width == (pred - (pred % width)) / width)){
            printf("Look at the two last pixels, there is a problem!\n");
            return;
        }
        pred = currentPixel;
        dequeue(path);
        i++;
    }



}
*/

struct command{
    int unitsToDrive;
    direction directionToTurnTo;
    int driveForward;
}; typedef struct command command;

void printCommand(command* c){
    char* fw = c->driveForward?"forward": "backwards";
    printf("Drive %i units %s, then turn to direction %i.\n", c->unitsToDrive, fw, c->directionToTurnTo);
}

//TODO: Create Commands
void createCommands(direction startRotation, int version){
    command** commands = malloc(1);
    int command_count = 0;

    int i=0;

    direction currentRotation = startRotation;
    PixelCoordinates lastTurningPoint = startPixel;

    //for version 1:
    int currentlyDrivingForward = 1;

    while(!isEmpty(path)){
        //get pixels

        int currentPixel = (int)(front(path)); //looks weird but is correct: inserted int instead of int*
        dequeue(path);

        printf("Pixel %i: Column %i, Row %i\n", i, currentPixel % width, (currentPixel - (currentPixel % width)) / width);

        if(!isEmpty(path)){
            int nextPixel = (int)(front(path));
            //dequeue(path);

            unsigned int current_column = currentPixel % width;
            unsigned int next_column = nextPixel % width;
            unsigned int current_row = (currentPixel - current_column) / width;
            unsigned int next_row = (nextPixel - next_column) / width;



            if(version==0){
                //Check if the two pixels are next to eachother
                if(current_column != next_column && current_row != next_row){
                    printf("Look at the last pixel and the next one: %d, %d; they arent next to each other\n", next_row, next_column);
                    return;
                }

                direction newRotation = -1;

                //Column
                if(current_column < next_column){
                    newRotation = right;
                }
                else if(current_column > next_column){
                    newRotation = left;
                }

                //Row
                if(current_row > next_row){
                    newRotation = up;
                }
                else if(current_row < next_row){
                    newRotation = down;
                }

                if(newRotation!=currentRotation){

                    int d = getDistance(lastTurningPoint.column, lastTurningPoint.row, current_column, current_row);
                    //printf("Drive %i units to pixel %i %i, then turn to Direction %i\n", d, current_column, current_row, newRotation);
                    command_count++;
                    commands = realloc(commands, command_count*sizeof(command));

                    command* nCom = malloc(sizeof(command));
                    nCom->directionToTurnTo = newRotation;
                    nCom->unitsToDrive = d;
                    nCom->driveForward = 1;
                    commands[command_count-1] = nCom;

                    //Update last turning point
                    lastTurningPoint.column = current_column;
                    lastTurningPoint.row = current_row;
                }
                currentRotation = newRotation;
            }
            else if(version==1){

                //If the two pixels are next to eachother
                if(current_column == next_column | current_row == next_row){

                    //if we're moving vertically on map
                    if(currentRotation==down && current_column == next_column){
                        int nextPixelIsInFrontOfUs = current_row < next_row && currentRotation == down;
                        int nextPixelIsBehindUs = current_row > next_row && currentRotation == down;
                        if((!currentlyDrivingForward && nextPixelIsInFrontOfUs) | (currentlyDrivingForward && nextPixelIsBehindUs)){
                            //we need to change if we are driving backwards or forward but need to keep our direction
                        }
                    }


                }

                //Check if the two pixels are next to eachother
                if(current_column != next_column && current_row != next_row){
                    printf("Look at the last pixel and the next one: %d, %d; they arent next to each other\n", next_row, next_column);

                }
                //Pixels are next to each other:
                else{
                    if(next_row<current_row && currentRotation==down){
                        //rückwärts fahren
                    }

                }
            }



        }


        i++;
    }

    for(int i=0; i<command_count; i++){
        printCommand(commands[i]);
    }
}


//TODO Hier ist Main Methode
int main(){
    int version = 1;

    loadImage("test.png");
    //printImage();
    //PixelColor* p = getPixel(52, 4);
    //printPixel(p);
    FindGreenPixel();
    printCoordinates(&startPixel);
    //printf("aaaaaaaa %s", map_image[0]);
    CalculatePath(version);
    //printf("Falsches Pixel besucht: %d\n", pixelsVisited[21*width+68]);
    //printf("\n52, 4 is green: %i", samePixelColor_2(52, 4, &green));

    //printPath();
    //createCommands(initialRotation);

    //test markpixelsasvisited:
    //initialRotation = up;
    //MarkPixelAsVisited(&startPixel, 1, initialRotation);

    printImage();
    //createCommands(initialRotation, version);

}