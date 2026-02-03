#include "vex.h"


using namespace vex;



int expoControl(int value){
    if (value > 0){
        //1.2(1.043)^x - 1.2 + 0.2x
        return (double) 1.2 * pow(1.043, value) -1.2 + 2 * value;
    } else {
        value = -value;
        value = (double) 1.2 * pow(1.043, value) -1.2 + 2 * value;
        value = -value;
        return value;
    }
}

bool isReverse = false;

double leftPow;
double rightPow;

double prevLeft = 0;
double prevRight = 0;

void DriveCode(){

    int r;
    if (isReverse) r = -1;
    else r = 1;

    int axis3 = Controller.Axis3.position() * r;
    int axis1 = -Controller.Axis1.position();
    
    axis1 = expoControl(axis1);
    axis3 = expoControl(axis3);

    leftPow =  (axis3  - axis1) * 0.9;
    rightPow = axis3 + axis1;

    //if (leftPow - prevLeft > 15 ) leftPow = prevLeft + 15;
    //else if (leftPow - prevLeft < -15 ) leftPow = prevLeft - 15;

    prevLeft = leftPow;
    //if (rightPow - prevRight > 15 ) rightPow = prevRight + 15;
    //else if (rightPow - prevRight < -15 ) rightPow = prevRight - 15;
    prevRight = rightPow;


    leftMotorA.setVelocity(leftPow ,percent);
    leftMotorB.setVelocity(leftPow ,percent);
    leftMotorC.setVelocity(leftPow ,percent);

    rightMotorA.setVelocity(rightPow,percent);
    rightMotorB.setVelocity(rightPow ,percent);
    rightMotorC.setVelocity(rightPow ,percent);


}