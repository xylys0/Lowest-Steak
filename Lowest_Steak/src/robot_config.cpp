#include "vex.h"
using namespace vex;

brain  Brain;


controller Controller(primary);

motor leftMotorA(PORT1,ratio18_1,true); //10
motor leftMotorB(PORT2,ratio18_1,false); //2
motor leftMotorC(PORT3,ratio18_1,true); //2

motor rightMotorA(PORT10,ratio18_1,true); //9
motor rightMotorB(PORT9,ratio18_1,false); //11
motor rightMotorC(PORT8,ratio18_1,true); //11

motor MotorBelt(PORT12,ratio18_1,false); //11
motor MotorControl(PORT20,ratio18_1,false); //11

inertial Inertial(PORT17);

sonar Ultra(Brain.ThreeWirePort.C);



motor_group LeftDriveSmart = motor_group(leftMotorA, leftMotorB,leftMotorC);
motor_group RightDriveSmart = motor_group(rightMotorA, rightMotorB, rightMotorC);

smartdrive Drivetrain = smartdrive(LeftDriveSmart, RightDriveSmart, Inertial, 319.19, 295, 40, mm, 1);




digital_out DigitalOutA = digital_out(Brain.ThreeWirePort.A);





