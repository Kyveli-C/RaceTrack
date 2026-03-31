// KChristoforou.cpp: A program using the TL-Engine
// Kyveli Christoforou G21305022

#include <TL-Engine.h>	// TL-Engine include file and namespace
using namespace tle;
#include <sstream>
#include <iostream>
using namespace std;

//**MOVEMENT**//
//SPEED
float speed = 0.2f;
float maxSpeed = 120.0f;
float enemySpeed = 20.0f;
float friction = 5.0f;
float boosterSpeed = 120.0f;

//ROTATION
float rotationSpeed = 0.5f;
float enemyRotationSpeed = 0.5f;

//WOBBLE MOVEMENT
bool isMovingUp = true;
bool isMovingDown = false;
bool isEnemyMovingUp = true;
bool isEnemyMovingDown = false;

//**ARENA**//
//HOVER
float hoverRadius = 3.0f;

//WALLS
int wallSide = 5;

//HORIZONTAL WALLS
float startingXOutside = -500.0;
float startingXInside = -300.0;
float finishXOutside = 1000.0;
float finishXInside = 750.0;

//VERTICAL WALLS
float startingZOutside = 500.0;
float startingZInside = 250.0;
float finishZOutside = -500.0;
float finishZInside = -250.0;
const int y = 0;

//**GAME**//
int healthPoints = 100;
bool hasGamesStarted = false;

//CHECKPOINTS
bool checkpoint0Reached = false;
bool checkpoint1Reached = false;
bool checkpoint2Reached = false;
bool checkpoint3Reached = false;
bool checkpoint4Reached = false;
//bool checkpoint5Reached = false;

bool checkpoint0EnemyReached = false;
bool checkpoint1EnemyReached = false;
bool checkpoint2EnemyReached = false;
bool checkpoint3EnemyReached = false;
bool checkpoint4EnemyReached = false;
bool checkpoint5EnemyReached = false;

int enemyStage = 0;

float checkRadius = 5.0f;
float objectsRadius = 5.0f;

// TIMERS
float countDownTimer = 3.0f;
float boostTimer = 0.0f;
float flareTimer = 2.0f;
float pauseBoost = 6.0f;
float crossTimer = 2.0;
float goTimer = 1.0f; //give some tme after Go message to display state 0
float chargingTimer=0.0f;

//BOOSTER
int sideBooster = 10;
bool boosterCollected = false;
bool booster2Collected = false;
bool pressForBoost = false;

int laps = 0; //keep track of laps
int enemyLaps = 0; //keep track of laps

bool reachedDummy1 = false;
bool reachedDummy2 = false;
bool reachedDummy3 = false;
bool reachedDummy4 = false;

//**FUNCTIONS**//
//WALLS
void creatingWallsHorizontal(IModel* walls[], IMesh* mWall, float wallSide, float x, float y, float z, int numberOfWalls,int startIndex)
{
	for (int i = 0; i < numberOfWalls; i++)
	{
		walls[startIndex+i] = mWall->CreateModel(x, y, z);
		walls[startIndex + i]->RotateLocalY(90);
		x += wallSide;
	}
}

void creatingWallsVertical(IModel* walls[], IMesh* mWall, float wallSide, float x, float y, float z, int numberOfWalls, int startIndex)
{
	for (int i = 0; i < numberOfWalls; i++)
	{
		walls[startIndex+i] = mWall->CreateModel(x, y, z);
		z -= wallSide;
	}
}

//WATER TANKS
void creatingWaterTanks(IModel* waterTanks[], IMesh* mWaterTank,  float x, float y, float z, float numberOfWaterTanks,int startIndex)
{
	for (int i = 0; i < numberOfWaterTanks; i++)
	{
		waterTanks[startIndex+i] = mWaterTank->CreateModel(x, y, z);
		z += 50;
	}
}

//COLLISIONS
bool sphereToBox(IModel* hoverCar, IModel* wall, float radius, int side)
{
	float dx = hoverCar->GetLocalX() - wall->GetLocalX();
	float dy = hoverCar->GetLocalY() - wall->GetLocalY();
	float dz = hoverCar->GetLocalZ() - wall->GetLocalZ();

	float distance = sqrt((dx * dx) + (dy * dy) + (dz * dz));

	float distanceBetween = radius + (side / 2.0f);

	if (distance < distanceBetween)
	{

		return true;
	}
	return false;
}
	
bool sphereToSphere(IModel* hoverCar, IModel* checkpoint, float radius, float checkRadius)
{
	float dx = hoverCar->GetLocalX() - checkpoint->GetLocalX();
	float dy = hoverCar->GetLocalY() - checkpoint->GetLocalY();
	float dz = hoverCar->GetLocalZ() - checkpoint->GetLocalZ();

	float distance = sqrt((dx * dx) + (dy * dy) + (dz * dz));

	float distanceBetween = radius + checkRadius;
	if (distance < distanceBetween) 
	{

		return true;
	}
	else {
		return false;
	}
}



void main()
{
	// Create a 3D engine (using TLX engine here) and open a window for it
	I3DEngine* myEngine = New3DEngine(kTLX);
	myEngine->StartWindowed();

	// Add default folder for meshes and other media
	myEngine->AddMediaFolder("C:\\ProgramData\\TL-Engine\\Media");
	myEngine->AddMediaFolder(".\\MediaEx2");
	
	

	/**** Set up your scene here ****/

	//**CAMERAS**//
	enum ECameraState
	{
		firstPerson,
		thirdPerson,
		freeMoving,
		surveillance
	};

	ECameraState activeCamera = freeMoving;
	enum gameStates { demo, countDown, paused, gameOver, stage0Complete, stage1Complete, stage2Complete, stage3Complete, stage4Complete,  raceComplete };
	gameStates state = demo;

	

	ICamera* mycamera = myEngine->CreateCamera(kManual);
	mycamera->SetPosition(0, 300, -750);
	mycamera->RotateX(20);
	float kCameraRotation = 1.0f;
	
	//**MODELS**//

	//DUMMIES
	IMesh* mDummy = myEngine->LoadMesh("dummy.x");
	IModel* dummy1 = mDummy->CreateModel(475, 0, 260);
	IModel* dummy2 = mDummy->CreateModel(-510, 0, 225);
	IModel* dummy3 = mDummy->CreateModel(-475, 0, -260);
	IModel* dummy4 = mDummy->CreateModel(510, 0, -225);
	IModel* dummy5 = mDummy->CreateModel(475, 0, 0);

	

	
	//SKY
	IMesh* mSkyBox = myEngine->LoadMesh("Skybox 07.x");
	IModel* skyBox = mSkyBox->CreateModel(0, -960, 0);

	//GROUND
	IMesh* mFloor = myEngine->LoadMesh("ground.x");
	IModel* floor = mFloor->CreateModel(0, 0, 0);
	floor->SetSkin("road.jpg");

	//HOVER CARS
	IMesh* mHoverCar = myEngine->LoadMesh("race2.x");
	
	IModel* hoverCar = mHoverCar->CreateModel(475, 0, -190);
	IModel* enemy = mHoverCar->CreateModel(475, 0, -50);
	
	hoverCar->SetSkin("RedGlow.jpg");
	enemy->SetSkin("purple.jpg");
		
	//CHECKPOINTS
	IMesh* mCheckpoint = myEngine->LoadMesh("Checkpoint.x");
	IModel* checkpoints[5];

	IModel* checkpoint1 = mCheckpoint->CreateModel(475, 0, 10); //Checkpoint 1
	checkpoint1->ScaleY(2);
    IModel * checkpoint2 = mCheckpoint->CreateModel(450, 0, 225); //Checkpoint 2
	checkpoint2->RotateY(90);
	checkpoint2->ScaleY(2);
    IModel * checkpoint3 = mCheckpoint->CreateModel(0, 0, 225); //Checkpoint 3
	checkpoint3->RotateY(90);
	checkpoint3->ScaleY(2);
    IModel * checkpoint4 = mCheckpoint->CreateModel(-475, 0, 0); //Checkpoint 4
	checkpoint4->ScaleY(2);
    IModel * checkpoint5 = mCheckpoint->CreateModel(0, 0, -225); //Checkpoint 5
	checkpoint5->RotateY(90);
	checkpoint5->ScaleY(2);
	
	checkpoint1->SetSkin("RedGlow.jpg");
	checkpoint2->SetSkin("purple.jpg");
	checkpoint3->SetSkin("green.jpg");
	checkpoint4->SetSkin("purple.jpg");
	checkpoint5->SetSkin("RedGlow.jpg");

	//WALLS
	IMesh* mWall = myEngine->LoadMesh("Wall.x");
	IModel* wallsHorizontal[760];
	IModel* wallsVertical[360];

	//HORIZONTAL WALLS
	creatingWallsHorizontal(wallsHorizontal, mWall, wallSide, -500.0, 0.0, 250.0, 200,0); //top outside   ------------------
	creatingWallsHorizontal(wallsHorizontal, mWall, wallSide, -450.0, 0.0, 200.0, 180,200); //top inside        ---------

	creatingWallsHorizontal(wallsHorizontal, mWall, wallSide, -450.0, 0.0, -200.0, 180.0,380); //bottom inside       -------
	creatingWallsHorizontal(wallsHorizontal, mWall, wallSide, -500.0, 0.0, -250.0, 200.0,560); //bottom outside  -----------------

	//VERTICAL WALLS
	creatingWallsVertical(wallsVertical, mWall, wallSide,450.0,0.0, 200.0, 80,0);  //right inside
	creatingWallsVertical(wallsVertical, mWall, wallSide,500.0, 0.0, 250.0, 100,80);  //right outside

	creatingWallsVertical(wallsVertical, mWall, wallSide, -450.0, 0.0, 200.0, 80,180);  //left inside
	creatingWallsVertical(wallsVertical, mWall, wallSide, -500.0, 0.0, 250.0, 100,260);  //left outside

	for (int i = 0; i < 760; i++)
	{
		wallsHorizontal[i]->SetSkin("wallSkin.jpg");
		wallsHorizontal[i]->ScaleY(2);
	}
	
	for (int i = 0; i < 360; i++)
	{
		wallsVertical[i]->SetSkin("wallSkin.jpg");
		wallsVertical[i]->ScaleY(2);
	}

	
	//ADDITIONAL-INSIDE THE RING-TO COLLIDE WITH
	
	//WATER TANKS
	IMesh* mWaterTank = myEngine->LoadMesh("TankSmall1.x");
	IModel* waterTanks[10];
	IModel* sunkenTanks[2];

	creatingWaterTanks(waterTanks, mWaterTank, 465.0, 0.0, 0.0, 5,0);

	creatingWaterTanks(waterTanks, mWaterTank, -465.0, 0.0, 0.0, 5,5);

	
	for (int i = 0; i < 2; i++)
	{
		sunkenTanks[0] = mWaterTank->CreateModel(-200, -3, 220);
		sunkenTanks[1] = mWaterTank->CreateModel(-200, -5, 240);

		sunkenTanks[0]->RotateLocalX(40);
		sunkenTanks[1]->RotateLocalX(-40);

	}
		
	//ISLES
	IMesh* mIsle = myEngine->LoadMesh("IsleStraight.x");
    IModel* LeftIsle = mIsle->CreateModel(-440, 0, 210);
	IModel* RightIsle = mIsle->CreateModel(-410, 0, -210);
	
	//BOOST PACKAGES
	IMesh* mBoost = myEngine->LoadMesh("flare.x");
	IModel* boost = mBoost->CreateModel(50, 0, 225);
	boost->Scale(3);
	boost->SetSkin("blue.jpg");
	IModel* boost2 = mBoost->CreateModel(-310, 0, -235);
	boost2->Scale(3);
	boost2->SetSkin("blue.jpg");
	

	//ADDIITONAL-NOT COLLADIBLE

	IMesh* mFire = myEngine->LoadMesh("flare.x");
	IModel* fire = mFire->CreateModel(-40, 0, -100);
	fire->Scale(30);

	IMesh* mTribune = myEngine->LoadMesh("Tribune1.x");
	IModel* tribune = mTribune->CreateModel(-20, 0, 0);

	IMesh* mTankSmall2 = myEngine->LoadMesh("TankSmall2.x");
	IModel* tankSmall = mTribune->CreateModel(60, 0, 30);

	ISprite* banner = myEngine->CreateSprite("backdrop.jpg", 0, 650);

	IMesh* mCross = myEngine->LoadMesh("Cross.x");
	IModel* cross = mCross->CreateModel(5, 100, -225);
	cross->RotateLocalY(90);
    cross->Scale(0.5);

	//**MESSAGES**//
	IFont* demoMessage = myEngine->LoadFont("Arial", 50);
	IFont* countDownMessage = myEngine->LoadFont("Arial", 50);
	IFont* stagesMessage = myEngine->LoadFont("Arial", 30);
	IFont* missedCheckpointMessage = myEngine->LoadFont("Arial", 50);  //if checkpoint is missed
	IFont* speedDisplayed = myEngine->LoadFont("Arial", 30);
	IFont* healthPointsDisplay = myEngine->LoadFont("Arial", 30);
	IFont* lapsDisplay = myEngine->LoadFont("Arial", 30);
	IFont* boostActiveDisplay = myEngine->LoadFont("Arial", 20);
	IFont* position = myEngine->LoadFont("Arial", 20);

	// The main game loop, repeat until engine is stopped
	while (myEngine->IsRunning())
	{
		// Draw the scene
		myEngine->DrawScene();

		float dT = myEngine->Timer();


		/**** Update your scene each frame here ****/

		
			//*********************************************************
			//					DEMO STATE
			//*********************************************************
		if (state == demo)
		{
			string startingMessage = " Press space to Start!";
			demoMessage->Draw(startingMessage, 640, 250, kRed, kCentre, kVCentre);

			//for the banner
			string stageDemo = "Stage:Demo";
			stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);

			if (myEngine->KeyHit(Key_Space))
			{
				state = countDown;
			}
		}

		    //*******************************************************
			//					COUNTDOWN STATE
			//*******************************************************
		if (state == countDown)
		{
			//for the banner
			string stageDemo = "Stage:Countdown";
			stagesMessage->Draw(stageDemo, 180, 670, kWhite, kCentre, kVCentre);

			countDownTimer -= dT;
			
			string countDown;
			countDown = to_string(countDownTimer);
			

			if (countDownTimer <= 3.0f && countDownTimer > 2.0f)
			{
				countDownMessage->Draw("3", 640, 320, kRed, kCentre, kVCentre);
			}
			if (countDownTimer <= 2.0f && countDownTimer > 1.0f)
			{
				countDownMessage->Draw("2", 640, 320, kRed, kCentre, kVCentre);
			}
			if (countDownTimer <= 1.0f && countDownTimer > 0.0f)
			{
				countDownMessage->Draw("1", 640, 320, kRed, kCentre, kVCentre);
			}
			if (countDownTimer <= 0.0f)
			{
				countDownMessage->Draw("GO!", 640, 320, kRed, kCentre, kVCentre);
				state = stage0Complete;
				
			}
		}

		//*********************************************************
		//					STAGE O COMPLETE
		//*********************************************************
		
		
			string health;
			health = to_string(healthPoints);
			healthPointsDisplay->Draw("Health Points:" + health, 100, 100, kRed, kLeft, kTop);
		
			goTimer -= dT;
			if (goTimer <= 0.0f)
			
				if (state == stage0Complete)
				{
					string stageDemo = "Stage:0";
					stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);
				}
			
			if (state == stage0Complete || state == stage1Complete || state == stage2Complete || state == stage3Complete || state == stage4Complete)
			{
				//show speed
				stringstream SpeedBackdrop;
				int absoluteSpeed = speed;
				SpeedBackdrop.clear();
				SpeedBackdrop << "Speed:" << absoluteSpeed;
				string showSpeed = SpeedBackdrop.str();
				speedDisplayed->Draw(showSpeed, 800, 670, kWhite, kCentre, kVCentre);

			
			//************************************
			//		CAMERA CONTROLS
			//************************************
			if (myEngine->KeyHeld(Key_Up))
			{
				mycamera->MoveZ(kCameraRotation);
			}
			if (myEngine->KeyHeld(Key_Down))
			{
				mycamera->MoveZ(-kCameraRotation);
			}
			if (myEngine->KeyHeld(Key_Left)) {
				mycamera->MoveX(-kCameraRotation);
			}
			if (myEngine->KeyHeld(Key_Right)) {
				mycamera->MoveX(kCameraRotation);
			}

			float mouseX = myEngine->GetMouseMovementX();
			mycamera->RotateLocalY(mouseX * kCameraRotation);



			if (myEngine->KeyHit(Key_1))//looks like the player is driving
			{
				activeCamera = firstPerson;
				mycamera->DetachFromParent();
				mycamera->ResetOrientation();
				mycamera->SetPosition(0, 5, 5);
				mycamera->AttachToParent(hoverCar);
			}
			if (myEngine->KeyHit(Key_2))
			{
				activeCamera = freeMoving;
				mycamera->DetachFromParent();
				mycamera->ResetOrientation();
				mycamera->RotateLocalX(20);
				mycamera->SetPosition(0, 300, -750);


			}
			if (myEngine->KeyHit(Key_3)) //the camera follows hover car from behind
			{
				//detach it from the other cameras
				activeCamera = thirdPerson;
				mycamera->DetachFromParent();
				mycamera->ResetOrientation();
				mycamera->SetPosition(0, 20, -60);
				mycamera->RotateLocalX(20);
				mycamera->AttachToParent(hoverCar);

			}
			if (myEngine->KeyHit(Key_4)) //the camera allows the whole scene to be visible
			{
				activeCamera = surveillance;
				mycamera->ResetOrientation();
				mycamera->SetPosition(0, 300, -750);
				mycamera->RotateLocalX(20);
				mycamera->LookAt(hoverCar);

			}

			if (myEngine->KeyHeld(Key_D))
			{
				hoverCar->RotateLocalY(rotationSpeed);
				//hoverCar->RotateLocalX(-0.1);
			}

			if (myEngine->KeyHeld(Key_A))
			{
				hoverCar->RotateLocalY(-rotationSpeed);
				//hoverCar->RotateLocalX(0.1);
			}

			if (myEngine->KeyHeld(Key_C)) {
				mycamera->ResetOrientation();
			}

			//*********************************			
			//         MOVEMENT
			//*********************************			

			//wobble

			if (isMovingUp)
			{
				hoverCar->MoveLocalY(0.5 * dT);
				if (hoverCar->GetLocalY() > 3.0f)
				{
					isMovingUp = false;
					isMovingDown = true;

				}
			}

			if (isMovingDown)
			{
				hoverCar->MoveLocalY(-0.5 * dT);
				if (hoverCar->GetLocalY() < 0.5f)
				{
					isMovingUp = true;
					isMovingDown = false;

				}
			}
			

			hoverCar->MoveLocalZ(speed * dT);
			//friction
			if (speed > 0)
			{
				speed -= friction * dT;
			}

			if (speed < 0)
			{
				speed += friction * dT;
			}


			if (myEngine->KeyHeld(Key_W))
			{
				speed += 0.22f;
				if (speed >= maxSpeed)
				{
					speed = maxSpeed;

				}
			}
			
			if (!pressForBoost && chargingTimer<=0.0f) {
				if (myEngine->KeyHeld(Key_Space) && myEngine->KeyHeld(Key_W))//boost
				{
					speed += 0.5f;
					if (speed >= maxSpeed)
					{
						speed = maxSpeed;
						pressForBoost = true;
						boostTimer = 0.0f;

					}
					hoverCar->MoveLocalY(0.5f);

					if (hoverCar->GetLocalY() >= 4.0f)
					{
						hoverCar->SetLocalY(4.0f);
					}
				}
			}

				//BOOST OVERHEATS-SPEED DECREASES
			if (pressForBoost)
			{    
				string secondsLeft = "2 seconds Left for Boost:";
				string boostString ="Booster Activated!";

				boostActiveDisplay->Draw(boostString, 500, 670, kRed, kCentre, kVCentre);

				//int absoluteTimer = boostTimer;
				
				
				

				boostTimer += dT; //life of timer

				if (boostTimer >= 2.0f)
				{
				
					boostActiveDisplay->Draw(secondsLeft, 500, 690, kRed, kCentre, kVCentre);
				}


				if (boostTimer >= 4.0f)
				{
					hoverCar->MoveLocalY(-0.1f);
					if (hoverCar->GetLocalY() <= 0.5f)
					{
						hoverCar->SetLocalY(0.5f);
					}
					pressForBoost = false;
					chargingTimer = +dT;
				}
			}
		
			if (!pressForBoost)
			{
				speed -= friction*dT;
			}


			if (chargingTimer >= 6.0f) 
			 {
				
				chargingTimer = 0.0;
			 }

			

			//BOOST PACKAGES
			if (!boosterCollected && sphereToBox(hoverCar, boost, hoverRadius, sideBooster))
			{
				speed *= 2;
				boosterCollected = true;
				
				if (speed >= maxSpeed)
				{
					speed = maxSpeed;
				}
				
			}

			if (boosterCollected) 
			 {
				 flareTimer--;
			     if(flareTimer<=0.0f)
				 {
					boost->SetPosition(1000, 1000, 1000);
					boosterCollected = false;
					speed -= friction * dT;
				 }
		     }

			if (!booster2Collected && sphereToBox(hoverCar, boost2, hoverRadius, sideBooster))
			{
				speed *= 2;
				booster2Collected = true;
				boostTimer = 0.0f;
			}

			if (booster2Collected)
			{
				flareTimer--;

				if (flareTimer <= 0.0f)
				{
					boost2->SetPosition(1000, 1000, 1000);
					booster2Collected = false;
					speed -= friction * dT;
				}
			}


			if (myEngine->KeyHeld(Key_S))
			{
				speed -= 0.1f;
				if (speed <= -maxSpeed)
				{
					speed = -maxSpeed;

				}

			}


			//*********************************			
			//         ENEMY
			//*********************************	

			
			

			if (isEnemyMovingUp)
			{
				enemy->MoveLocalY(0.5 * dT);
				if (enemy->GetLocalY() > 5.0f)
				{
					enemy->SetLocalY(5.0f);
					isEnemyMovingUp = false;	
					isEnemyMovingDown = true;
				}
			}

			if (isEnemyMovingDown)
			{
				enemy->MoveLocalY(-0.5 * dT);
				if (enemy->GetLocalY() < 0.5f)
				{
					//isEnemyMovingUp = true;
					isEnemyMovingDown = false;
				}
			}

			enemy->MoveLocalZ(enemySpeed* dT);
			//move to the left

			if (!reachedDummy2){
				if (enemy->GetLocalX() >= 475 && enemy->GetLocalZ() >= 225)
				{
					enemy->LookAt(dummy2);
					reachedDummy2 = true;
				}

			}

			//move towards the back
			if (!reachedDummy3)
			{
				if (enemy->GetLocalX() <= -475 && enemy->GetLocalZ() >= 225)
				{
					enemy->LookAt(dummy3);
					reachedDummy3 = true;
				}
			}


			//move to the right

			if (!reachedDummy4)
			{
				if (enemy->GetLocalX() <= -475 && enemy->GetLocalZ() <= -225)
				{
					enemy->LookAt(dummy4);
					reachedDummy4 = true;
				}
			}

			//move forward
			if (!reachedDummy1)
			{
				if (enemy->GetLocalX() >= 475 && enemy->GetLocalZ() <= -225)
				{
					enemy->LookAt(dummy1);
					reachedDummy1 = true;

				}
			}

			if (sphereToSphere, hoverCar, dummy5, checkRadius, objectsRadius)
			{
				{
					reachedDummy1 = false;
					reachedDummy2 = false;
					reachedDummy3 = false;
					reachedDummy4 = false;
				}
			}


			//enemy laps
			if (enemyStage == 0) {
				if (sphereToSphere(enemy, checkpoint1, hoverRadius, objectsRadius))
				{
					checkpoint1EnemyReached = true;
					enemyStage=1;
				}
			}

			if (enemyStage == 1)
			{
				if (checkpoint1EnemyReached)
				{
					if (sphereToSphere(enemy, checkpoint2, hoverRadius, objectsRadius))
					{
						checkpoint2EnemyReached = true;
						enemyStage=2;
					}
				}
			}

			if (enemyStage == 2)
			{
				if (checkpoint2EnemyReached)
				{
					if (sphereToSphere(enemy, checkpoint3, hoverRadius, objectsRadius))
					{
						checkpoint3EnemyReached = true;
						enemyStage=3;
					}
				}
			}
			
			if (enemyStage == 3)
			{
				if (checkpoint3EnemyReached)
				{
					if (sphereToSphere(enemy, checkpoint4, hoverRadius, objectsRadius))
					{
						checkpoint4EnemyReached = true;
						enemyStage=4;
					}
				}
			}

			if (enemyStage == 4)
			{
				if (checkpoint4EnemyReached)
				{
					if (sphereToSphere(enemy, checkpoint5, hoverRadius, objectsRadius))
					{
						checkpoint5EnemyReached = true;
						enemyLaps++;

						checkpoint1EnemyReached = false;
						checkpoint1EnemyReached = false;
						checkpoint1EnemyReached = false;
						checkpoint1EnemyReached = false;
						checkpoint1EnemyReached = false;
						enemyStage=0;
					}
				}
			}

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
						//***************************************
						//             COLLISIONS
						//***************************************


			float collisionTimer = 0.0f;

			//HOVER TO WALLS -5 POINTS
				//VERTICAL WALLS
			for (int i = 0; i < 360; i++) //array of walls
			{
				if (sphereToBox(hoverCar, wallsVertical[i], hoverRadius, wallSide))  //collision
				{
					if (collisionTimer <= 0.0f)
					{
						if (hoverCar->GetX() < wallsVertical[i]->GetX())
						{
							hoverCar->MoveX(-100.0f * dT);  //boost the push from the collision 
							healthPoints -= 5;
							collisionTimer = 0.5f;  //set the timer to something else-so that after a collison some time has passed to have another one
							speed *= 0.75f;  //reduce speed after collison
						}
						else
						{
							hoverCar->MoveX(100.0f * dT);  //no boost needed-speed is already high
							healthPoints -= 5;
							collisionTimer = 0.5f;
							speed *= 0.75f;
						}
					}
				}
			}


			for (int i = 0; i < 760; i++)
			{

				if (sphereToBox(hoverCar, wallsHorizontal[i], hoverRadius, wallSide))
				{
					if (hoverCar->GetZ() > wallsHorizontal[i]->GetZ())
					{
						hoverCar->MoveZ(100.0f * dT);
						healthPoints -= 5;
						collisionTimer = 0.75f;
						speed *= 0.5f;
					}
					else
					{
						hoverCar->MoveZ(-100.0f * dT);
						healthPoints -= 5;
						collisionTimer = 0.75f;
						speed *= 0.5f;
					}
				}
			}


			//HOVER TO ENEMY HOVER -15 POINTS
			if (sphereToSphere(hoverCar, enemy, hoverRadius,checkRadius))
			{
				if (hoverCar->GetZ() < enemy->GetZ())
				{
					hoverCar->MoveZ(-200.0f * dT);
					enemy->MoveZ(200.0f * dT);
					healthPoints -= 15;
					collisionTimer = 0.25f;
					speed *= 0.25f;
				}
				else
				{
					hoverCar->MoveZ(200.0f * dT);
					enemy->MoveZ(200.0f * dT);
					collisionTimer = 0.25f;
					speed *= 0.25f;
				}
			}

			//HOVER TO CHECKPOINTS -5 POINTS
		//for (int i = 0; i < 5; i++)
		//	{
			//	if (sphereToSphere(hoverCar, checkpoint1, hoverRadius))
			//	{
			//		hoverCar->MoveLocalX(-5);
			//		healthPoints -= 5;
			//	}
			////}

			//	if (sphereToSphere(hoverCar, checkpoint2, hoverRadius))
			//	{
			//		hoverCar->MoveLocalX(-5);
			//		healthPoints -= 5;
			//	}

			//	if (sphereToSphere(hoverCar, checkpoint3, hoverRadius))
			//	{
			//		hoverCar->MoveLocalX(-5);
			//		healthPoints -= 5;
			//	}

			//	if (sphereToSphere(hoverCar, checkpoint4, hoverRadius))
			//	{
			//		hoverCar->MoveLocalX(-5);
			//		healthPoints -= 5;
			//	}

			//HOVER TO SUNKEN WATERTANKS -15 POINTS
			for (int i = 0; i < 2; i++)
			{
				if (sphereToSphere(hoverCar, sunkenTanks[i], hoverRadius,objectsRadius))
				{
					hoverCar->MoveX(200.0f * dT);
					healthPoints -= 15;
					collisionTimer = 0.25f;
					speed *= 0.25f;
				}
			}

			//WATER TANKS -10 POINTS
			for (int i = 0; i < 10; i++)
			{
				if (sphereToSphere(hoverCar, waterTanks[i], hoverRadius,objectsRadius))
				{
					hoverCar->MoveX(200.0f * dT);
					healthPoints -= 5;
					collisionTimer = 0.5f;
					speed *= 0.5f;
				}
			}

			// ISLES -5 POINTS
			if (sphereToSphere(hoverCar, LeftIsle, hoverRadius, objectsRadius))
			{
				hoverCar->MoveX(200.0f * dT);
				healthPoints -= 5;
				collisionTimer = 0.5f;
				speed *= 0.5f;
			}

			if (sphereToSphere(hoverCar, RightIsle, hoverRadius, objectsRadius))
			{
				hoverCar->MoveX(200.0f * dT);
				healthPoints -= 5;
				collisionTimer = 0.5f;
				speed *= 0.5f;
			}
			

			// CHANGE STATE:

			// Change to Stage 1 Complete

			if (state == stage0Complete && sphereToSphere(hoverCar, checkpoint1, hoverRadius,checkRadius))
			{
				state = stage1Complete;
				checkpoint0Reached = true;
			}
			
			//DISPLAY LAPS
			string lapsCompleted;
			lapsCompleted = to_string(laps);

			string enemyLapsCompleted;
			enemyLapsCompleted = to_string(enemyLaps);

			

			if (laps > enemyLaps)
			{
				lapsDisplay->Draw("Lap:" + lapsCompleted + "/3", 900, 150, kRed, kRight, kTop);
				lapsDisplay->Draw("Enemy Lap:" + enemyLapsCompleted + "/3", 900, 200, kWhite, kRight, kTop);
			}
			else 
			{
				lapsDisplay->Draw("Lap:" + lapsCompleted + "/3", 900, 200, kRed, kLeft, kTop);
				lapsDisplay->Draw("Enemy Lap:" + enemyLapsCompleted + "/3", 900, 150, kWhite, kLeft, kTop);
			}


			//pause game
			if (myEngine->KeyHit(Key_P))
			{
				state = paused;
			}

			


			//*********************************************************
				//					STAGE 1 COMPLETE
			//*********************************************************
			if (state == stage1Complete)
			{
				string stageDemo = "Stage:1";
				stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);
				/*string stageDemo = "Stage:1";
				stagesMessage->Draw(stageDemo, 400, 670, kWhite, kCentre, kVCentre);*/
			}

			if (state == stage1Complete && sphereToSphere(hoverCar, checkpoint2, hoverRadius,checkRadius))
			{
				//if (checkpoint0Reached) {
				state = stage2Complete;
				checkpoint1Reached = true;
				
			}
			/*else
			   {
			        string missed = "Checkpoint missed! Please go back";
					missedCheckpointMessage->Draw(missed, 200, 670, kWhite, kCentre, kVCentre);
				}
			*/


			//*********************************************************
				//					STAGE 2 COMPLETE
			//*********************************************************
			if (state == stage2Complete)
			{
				string stageDemo = "Stage:2";
				stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);
			}

			if (state == stage2Complete && sphereToSphere(hoverCar, checkpoint3, hoverRadius,checkRadius))
			{
				state = stage3Complete;
				checkpoint1Reached = true;
			}
			//*********************************************************
				//					STAGE 3 COMPLETE
			//*********************************************************
			if (state == stage3Complete)
			{
				string stageDemo = "Stage:3";
				stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);
			}

			if (state == stage3Complete && sphereToSphere(hoverCar, checkpoint4, hoverRadius,checkRadius))
			{
				state = stage4Complete;
				checkpoint1Reached = true;
			}

			//*********************************************************
				//					STAGE 4 COMPLETE
			//*********************************************************
			if (state == stage4Complete)
			{
				string stageDemo = "Stage:4";
				stagesMessage->Draw(stageDemo, 200, 670, kWhite, kCentre, kVCentre);
			}

			if (state == stage4Complete && sphereToSphere(hoverCar, checkpoint5, hoverRadius,checkRadius))
			{

					laps++;
					cross->SetPosition(5, 5, -225);


					//RESET CHECKPOINTS
					checkpoint0Reached = false;
					checkpoint1Reached = false;
					checkpoint2Reached = false;
					checkpoint3Reached = false;
					checkpoint4Reached = false;

					state = stage0Complete; //reset

				
					if (laps == 3)
					{
						state = raceComplete;
					}

				
			}

			if (hoverCar->GetX() > 15 && hoverCar->GetZ() < -220)
			{
				cross->SetPosition(5, 100, -225);
			}
			


			//*********************************************************
			//					PAUSED STATE
			//*********************************************************
			if (state == paused)
			{
				if (myEngine->KeyHit(Key_P))
				{
					state = stage0Complete;
				}
			}

			

			//*********************************************************
			//					RACE COMPLETE STATE
			//*********************************************************
			if (state == raceComplete)
			{
				string stageDemo = "Stage:Race is Completed";
				stagesMessage->Draw(stageDemo, 200, 150, kWhite, kCentre, kVCentre);
				//speed = 0;
			}
			





			//exit game
			if (myEngine->KeyHit(Key_Escape))
			{
				myEngine->Stop();
			}



			//*********************************************************
			//					RESTART
			//*********************************************************

			if (myEngine->KeyHit(Key_R))
			{
					state = stage0Complete;
					speed = 0.0f;
					hoverCar->SetPosition(475, 0, -190);
					enemy->SetPosition(475, 0, -50);
					healthPoints = 0;
					laps = 0;

			}



		
		}
	}
	

	// Delete the 3D engine now we are finished with it
	myEngine->Delete();
}

