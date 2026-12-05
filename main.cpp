#include <iostream>
#include <cmath>
#include <cstdlib>

constexpr double Pi = 3.14159265358979323846;

namespace Vectoral{
    class Vector3{
        public:
            double x,y,z;
            Vector3(double xVal , double yVal , double zVal) : x(xVal) , y(yVal) , z(zVal) {}
            Vector3() {
                x = 0;
                y = 0;
                z = 0;
            }
    };
    class Vector2{
        public:
            double x,y;
            Vector2(double xVal , double yVal) : x(xVal) , y(yVal) {};
            Vector2() {
                x = 0;
                y = 0;
            }
    };
    double toRadians(double degree) {
        return degree*Pi/180;
    }
    Vector3 rotateX(Vector3 object , double degree) {
        double angle = toRadians(degree);
        double newY = object.y * std::cos(angle)
        - object.z * std::sin(angle);
        double newZ = object.y*std::sin(angle)
        + object.z*std::cos(angle);
        return Vector3(object.x , newY , newZ);
    }
    Vector3 rotateY(Vector3 object , double degree) {
        double angle = toRadians(degree);
        double newX = object.x*std::cos(angle)  +
        object.z * std::sin(angle);
        double newZ = -object.x*std::sin(angle) +
        object.z * std::cos(angle);
        return Vector3(newX , object.y , newZ);
    }
    Vector3 rotateZ(Vector3 object , double degree) {
        double angle = toRadians(degree);
        double newX = object.x * std::cos(angle) 
        - object.y*std::sin(angle);
        double newY = object.x * std::sin(angle) +
        object.y * std::cos(angle);
        return Vector3(newX,newY,object.z);
    }
    Vector3 rotate(Vector3 object , double angleX , double angleY , double angleZ) {
        Vector3 vector1 = rotateX(object,angleX);
        Vector3 vector2 = rotateY(vector1,angleY);
        Vector3 vector3 = rotateZ(vector2,angleZ);
        return vector3;
    }
    void rotateArray(Vector3 array[] , int size , double angleX , double angleY , double angleZ ) {
        for(int i = 0 ; i < size ; i++) {
            array[i] = rotate(array[i] , angleX , angleY , angleZ);
        }
    }
    void printArray(Vector3 array[] , int size) {
        for(int i = 0 ; i < size ; i++) {
            std::cout <<"X: "<< array[i].x << ", Y: " << array[i].y << ", Z:" << array[i].z << "\n";
        }
    }
    void printArray(Vector2 array[] , int size) {
        for(int i = 0 ; i < size ; i++) {
            std::cout <<"X: "<< array[i].x << ", Y: " << array[i].y << "\n";
        }
    }
    void printArray(char array[20][40]) {
        for(int i = 0 ; i < 20 ; i++) {
            for(int j = 0 ; j < 40 ; j++) {
                std::cout <<array[i][j];
            }
            std::cout << "\n";
        }
    }
    Vector2 project(Vector3 object , double K , double D) {
        double screenX = 20 + object.x * K / (object.z + D);
        double screenY = 10 + object.y * K / (object.z + D);
        return Vector2(screenX,screenY);
    }
    void projectArray(Vector3 array3d[] , Vector2 array2d[] , int size, double K , double D) {
        for(int i = 0 ; i < size ; i++) {
            array2d[i] = project(array3d[i] , K , D);
        }
    }
    void fillBuffer(char buffer[20][40] , char letter) {
        for(int i = 0 ; i < 20 ; i++) {
            for(int j = 0 ; j < 40 ; j++) {
                buffer[i][j] = letter;
            }
        }
    }
    void setPixel(char buffer[20][40] , int x , int y , char letter) {
        if( x >= 40 || x < 0 || y >= 20 || y < 0) {
            return;
        }
        buffer[y][x] = letter;
    }
    void drawLine(char buffer[20][40] , Vector2 begin , Vector2 end , char letter) {
        begin.x = std::round(begin.x);
        begin.y = std::round(begin.y);
        end.x=std::round(end.x);
        end.y =std::round(end.y);
        int dx = std::abs(static_cast<int>(end.x) - static_cast<int>(begin.x));
        int dy = std::abs(static_cast<int>(end.y) - static_cast<int>(begin.y));
        int sx = (begin.x < end.x) ? 1 : -1;
        int sy = (begin.y < end.y) ? 1 : -1;
        int pX = 2 * dy - dx;
        int pY = 2 * dx - dy;
        setPixel(buffer,begin.x,begin.y,letter);
        if(dx > dy) {
            while(begin.x != end.x || begin.y != end.y) {
                if(pX > 0) {
                    begin.x += sx;
                    begin.y += sy;
                    pX+= 2 * dy - 2*dx;
                    setPixel(buffer,begin.x,begin.y,letter);
                } else{
                    begin.x += sx;
                    pX+= 2*dy;
                    setPixel(buffer,begin.x,begin.y,letter);
                }
            }
        } else{
            while(begin.x != end.x || begin.y != end.y) {
                if(pY > 0) {
                    begin.x += sx;
                    begin.y += sy;
                    pY+= 2 * dx - 2*dy;
                    setPixel(buffer,begin.x,begin.y,letter);
                } else{
                    begin.y += sy;
                    pY+= 2*dx;
                    setPixel(buffer,begin.x,begin.y,letter);
                }
            }
        }
    }
    void drawEdges(int edges[12][2] , Vector2 array2D[8] , char buffer[20][40],char letter) {
        for(int i = 0 ; i < 12 ; i++) {
            drawLine(buffer,array2D[edges[i][0]] , array2D[edges[i][1]] , letter );
        }
    }
    void copyVertices(Vectoral::Vector3 original[8] , Vectoral::Vector3 source[8]) {
        for(int i = 0 ;i < 8 ; i++) {
            original[i].x = source[i].x;
            original[i].y = source[i].y;
            original[i].z = source[i].z;
        }
    }
}

int main() {
    Vectoral::Vector3 vertices[8] {
        {-1, -1, -1},
        { 1, -1, -1},
        {-1,  1, -1},
        { 1,  1, -1},
        {-1, -1,  1},
        { 1, -1,  1},
        {-1,  1,  1},
        { 1,  1,  1}
    };
    Vectoral::Vector3 originalVertices[8];
    Vectoral::copyVertices(originalVertices,vertices);
    Vectoral::Vector2 vertices2D[8];
    char buffer[20][40];
    int edges[12][2] = {
    {0, 1},
    {0, 2},
    {0, 4},
    {1, 3},
    {1, 5},
    {2, 3},
    {2, 6},
    {3, 7},
    {4, 5},
    {4, 6},
    {5, 7},
    {6, 7}
    };
        double angleX = 0.30;
        double angleY = 0.30;
        double angleZ = 0.15;
        while(1) {
            Vectoral::copyVertices(vertices,originalVertices);
            Vectoral::rotateArray(vertices,8,angleX,angleY,angleZ);
            Vectoral::projectArray(vertices,vertices2D,8,140,25);
            angleX += 0.2;
            angleY += 0.2;
            angleZ += 0.1;
            Vectoral::fillBuffer(buffer,'.');
            Vectoral::drawEdges(edges,vertices2D,buffer,'#');
            std::cout << "\033[H";
            Vectoral::printArray(buffer);

        }
    return 0;
}
