#include <iostream>
#include <cmath>

constexpr double Pi = 3.141592653589793; 

class Vector3{
    public:
        double x;
        double y;
        double z;
        Vector3(double xVal , double yVal , double zVal) : x(xVal) , y(yVal) , z(zVal) {};
};

double toRadians(double degrees) {
    return degrees*Pi/180;
}

Vector3 rotateX(Vector3 object , double degree) {
    double Angle = toRadians(degree);
    double newY = object.y * std::cos(Angle) 
    - object.z * std::sin(Angle);

    double newZ = object.y * std::sin(Angle)
    + object.z * std::cos(Angle);

    return Vector3(object.x , newY , newZ);
}

Vector3 rotateY(Vector3 object , double degree) {
    double Angle = toRadians(degree);
    double newX = object.x * std::cos(Angle) 
    + object.z * std::sin(Angle);

    double newZ = - object.x * std::sin(Angle)
    + object.z * std::cos(Angle);

    return Vector3(newX , object.y , newZ);
}

Vector3 rotateZ(Vector3 object , double degree) {
    double Angle = toRadians(degree);
    double newX = object.x * std::cos(Angle) 
    - object.y * std::sin(Angle);

    double newY = object.x * std::sin(Angle)
    + object.y * std::cos(Angle);

    return Vector3(newX , newY , object.z);
}
double magnitude(Vector3 object) {
    return std::sqrt(object.x * object.x + object.y * object.y + object.z * object.z);
}

class Vector2{
    public:
        double x;
        double y;
        Vector2(double xVal , double yVal) : x(xVal) , y(yVal) {};
        Vector2() : x(0), y(0) {};
};

Vector2 project(Vector3 point, double K, double D) {
    double screenX = point.x * K / (point.z + D);
    double screenY = point.y * K / (point.z + D);
    return Vector2(screenX,screenY);
}
int main() {
    Vector3 vertices[8] = {
    Vector3(-1, -1, -1),
    Vector3( 1, -1, -1),
    Vector3(-1,  1, -1),
    Vector3( 1,  1, -1),
    Vector3(-1, -1,  1),
    Vector3( 1, -1,  1),
    Vector3(-1,  1,  1),
    Vector3( 1,  1,  1)
    };
    for(int i = 0 ; i < 8 ; i++){
        vertices[i] = rotateX(vertices[i] , 30);
        vertices[i] = rotateY(vertices[i] , 30);
        vertices[i] = rotateZ(vertices[i] , 30);
    }
    for(int i = 0 ; i < 8 ; i++) {
        std::cout <<"Vertex " << i << " : "<< "X: "<< vertices[i].x << " , Y: " << vertices[i].y << " , Z: " << vertices[i].z << '\n';
    }
    Vector2 projectedVertices[8];
    for(int i = 0 ; i < 8 ; i++) {
        projectedVertices[i] = project(vertices[i], 20, 5);
    }
    for (int i = 0; i < 8; i++) {
    std::cout << "Projected Vertex " << i << " : X: " << projectedVertices[i].x << " , Y: " << projectedVertices[i].y << '\n';
    }
    
}