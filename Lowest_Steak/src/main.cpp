/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       xd19b                                                     */
/*    Created:      2/18/2025, 10:30:45 AM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

using namespace vex;

// A global instance of competition
competition Competition;


// define your global instances of motors and other devices here

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {




  leftMotorA.setVelocity(50,percent);
leftMotorB.setVelocity(50,percent);
leftMotorC.setVelocity(50,percent);

rightMotorA.setVelocity(50,percent);
rightMotorB.setVelocity(50,percent);
rightMotorC.setVelocity(50,percent);

MotorBelt.setVelocity(100,percent);
MotorControl.setVelocity(100,percent);


  leftMotorA.setStopping(hold);
  leftMotorB.setStopping(hold);
  leftMotorC.setStopping(hold);
  
  rightMotorA.setStopping(hold);
  rightMotorB.setStopping(hold);
  rightMotorC.setStopping(hold);

Inertial.calibrate(3);
// Print that the Inertial Sensor is calibrating while
// waiting for it to finish calibrating.
while(Inertial.isCalibrating()){
    wait(50, msec);
}

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/




void autonomous(void) {
  // ..........................................................................
  // Insert autonomous user code here.
  // ..........................................................................
  return;

  LeftDriveSmart.spin(forward);
  RightDriveSmart.spin(reverse);

  LeftDriveSmart.setVelocity(100,percent);
  RightDriveSmart.setVelocity(75,percent);
  wait(1000,msec);
  LeftDriveSmart.setVelocity(75,percent);
  RightDriveSmart.setVelocity(100,percent);
  wait(500,msec);
  LeftDriveSmart.setVelocity(0,percent);
  RightDriveSmart.setVelocity(0,percent);

  

}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void aPressed(){
  isReverse = !isReverse;
}

bool pnumatic_cont = false;

void bPressed(){
  pnumatic_cont = !pnumatic_cont;
}

void usercontrol(void) {
  // User control code here, inside the loop
    leftMotorA.spin(forward);
    leftMotorB.spin(forward);
    leftMotorC.spin(forward);

    rightMotorA.spin(forward);
    rightMotorB.spin(forward);
    rightMotorC.spin(forward);



  
  
  while (1) {
    Controller.ButtonA.pressed(aPressed);
    Controller.ButtonB.pressed(bPressed);

    Controller.Screen.newLine();
    Controller.Screen.print(Ultra.distance(mm));

    DigitalOutA.set(pnumatic_cont);


    if (Controller.ButtonL1.pressing()){
      MotorBelt.spin(reverse);

    }else if (Controller.ButtonL2.pressing()){
      MotorBelt.spin(forward);      
    } else {
      MotorBelt.stop();
    }

    if (Controller.ButtonR1.pressing()){
    MotorControl.spin(reverse);
    } else if (Controller.ButtonR2.pressing()){
      MotorControl.spin(forward);
      
    }else {
      MotorControl.stop();
    }

    


   
    DriveCode();
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.
    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.
    // ........................................................................

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
