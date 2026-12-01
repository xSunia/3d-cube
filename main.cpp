#include <iostream>
#include <cmath>

constexpr double pi = 3.141592653589793;

namespace Vectoral{
    class Vector3{
        public:
            double x,y,z;
            Vector3(double xVal , double yVal , double zVal) : x(xVal) , y(yVal) , z(zVal) {}
    };
    double toRadians(double value) {
        return value * pi / 180;
    }
    Vector3 rotationX(const Vector3 &object , double degree) {
        double angle = toRadians(degree);
        double newY = object.y * std::cos(angle)
        - object.z * std::sin(angle);
        
        double newZ = object.y * std::sin(angle)
        + object.z * std::cos(angle);

        return Vector3(object.x , newY , newZ);
    } 
    Vector3 rotationY(const Vector3 &object , double degree) {
        double angle = toRadians(degree);
        double newX = object.x * std::cos(angle)
        + object.z * std::sin(angle);

        double newZ = -object.x * std::sin(angle)
        + object.z * std::cos(angle);

        return Vector3(newX , object.y , newZ);
    }
    Vector3 rotationZ(const Vector3 &object , double degree) {
        double angle = toRadians(degree);
        double newX = object.x * std::cos(angle)
        - object.y * std::sin(angle);

        double newY = object.x * std::sin(angle)
        + object.y * std::cos(angle);

        return Vector3(newX , newY , object.z);
    }
    Vector3 rotation(const Vector3 &object , double degreeX , double degreeY , double degreeZ) {
        Vector3 vector1 = rotationX(object, degreeX);
        Vector3 vector2 = rotationY(vector1 , degreeY);
        Vector3 vector3 = rotationZ(vector2 , degreeZ);

        return Vector3(vector3.x , vector3.y , vector3.z);
    }
    void rotateArray(Vectoral::Vector3 array[] , int size , double degreeX , double degreeY , double degreeZ) {
        for(int i = 0 ; i < size ; i++) {
            array[i] = rotation(array[i] , degreeX,degreeY,degreeZ);
        }
    }
    
    class Vector2{
        public:
            double x,y;
            Vector2(double xVal , double yVal) : x(xVal) , y(yVal) {}
            Vector2() : x(0), y(0) {}
    };
    void printArray(const Vectoral::Vector3 array[] , int size) {
        for(int i = 0 ; i < size ; i++) {
            std::cout << "["<<i+1<<"] X: " << array[i].x << " , Y: " << array[i].y << " , Z: " << array[i].z << "\n";
        }
    }
    void printArray(const Vectoral::Vector2 array[] , int size) {
        for(int i = 0 ; i < size ; i++) {
            std::cout << "["<<i+1<<"] X: " << array[i].x << " , Y: " << array[i].y << "\n";
        }
    }
    Vector2 projection(Vector3 object , double K , double D) {
        double screenX = object.x * K / (object.z + D);
        double screenY = object.y *K / (object.z + D);

        return Vector2(screenX,screenY);
    }
    void arrayProjection(const Vectoral::Vector3 array[] , Vectoral::Vector2 projected[] , int size , double K , double D) {
        for(int i = 0 ; i < size ; i++) {
            projected[i] = projection(array[i] , K ,D);
        }
    }
}

int main() {
    Vectoral::Vector3 vertices[8] {
        Vectoral::Vector3(-1,-1,-1),
        Vectoral::Vector3(1,-1,-1),
        Vectoral::Vector3(-1,1,-1),
        Vectoral::Vector3(1,1,-1),
        Vectoral::Vector3(-1,-1,1),
        Vectoral::Vector3(1,-1,1),
        Vectoral::Vector3(-1,1,1),
        Vectoral::Vector3(1,1,1)
    };
    Vectoral::Vector2 vertices2D[8];
    Vectoral::printArray(vertices , 8);

    Vectoral::arrayProjection(vertices , vertices2D , 8 , 5,20);
    Vectoral::printArray(vertices2D , 8);
}
