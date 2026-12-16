#include "Player.h"

namespace
{
	constexpr int FRAME_SIZE = 16;            // each frame on the sheet is 16x16 pixels
	constexpr float PIXEL_SCALE = 4.f;        // draw every sheet pixel as a 4x4 block on screen
	constexpr float WALK_SPEED = 300.f;       // pixels per second
	constexpr float SPRINT_MULTIPLIER = 1.75f;
}

//Initializer functions
void Player::initAnimations()
{
	//                                  key           sec/frame  col row frames  width       height
	this->animationComponent->addAnimation("IDLE_DOWN",  0.25f,   0,  0,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("IDLE_UP",    0.25f,   0,  9,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("IDLE_LEFT",  0.25f,   0, 10,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("IDLE_RIGHT", 0.25f,   0, 11,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_DOWN",  0.12f,   0,  1,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_UP",    0.12f,   0,  2,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_LEFT",  0.12f,   0,  3,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_RIGHT", 0.12f,   0,  4,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("RUN_DOWN",   0.08f,   0,  5,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("RUN_UP",     0.08f,   0,  6,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("RUN_LEFT",   0.08f,   0,  7,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("RUN_RIGHT",  0.08f,   0,  8,  4,  FRAME_SIZE, FRAME_SIZE);

	// Show the first idle frame right away instead of the whole sheet
	this->animationComponent->play("IDLE_DOWN", 0.f);
}


//Constructors and Destructors
Player::Player(float x, float y, sf::Texture& textureSheet)
	: sprinting(false), facing("DOWN")
{
	this->setTexture(textureSheet);
	this->sprite.setScale({ PIXEL_SCALE, PIXEL_SCALE });

	this->createMovementComponent(WALK_SPEED);
	this->createAnimationComponent();

	// Hitbox around the lower body: sheet pixels x 3-12, y 8-15 (body and feet),
	// multiplied by PIXEL_SCALE because the offset is in screen pixels
	this->createHitboxComponent(3 * PIXEL_SCALE, 8 * PIXEL_SCALE, 10 * PIXEL_SCALE, 8 * PIXEL_SCALE);

	this->setPosition(x, y);
	this->initAnimations();
}

Player::~Player()
{
}


//Modifiers
void Player::setSprinting(const bool sprinting)
{
	this->sprinting = sprinting;
	this->movementComponent->setSpeedMultiplier(sprinting ? SPRINT_MULTIPLIER : 1.f);
}


//Functions
void Player::updateAnimation(const float& dt)
{
	const sf::Vector2f& velocity = this->movementComponent->getVelocity();

	// Standing still: breathe in whichever direction we last moved
	if (velocity.x == 0.f && velocity.y == 0.f)
	{
		this->animationComponent->play("IDLE_" + this->facing, dt);
		return;
	}

	// Moving: remember the direction so the idle animation can use it later
	if (std::abs(velocity.x) > std::abs(velocity.y))  // mostly sideways
		this->facing = velocity.x < 0.f ? "LEFT" : "RIGHT";
	else                                                    // mostly up/down
		this->facing = velocity.y < 0.f ? "UP" : "DOWN";

	// "WALK_" or "RUN_" + the direction, e.g. "RUN_LEFT"
	const std::string gait = this->sprinting ? "RUN_" : "WALK_";
	this->animationComponent->play(gait + this->facing, dt);
}

void Player::update(const float& dt)
{
	this->movementComponent->update(dt);
	this->hitboxComponent->update(); // after moving, so the hitbox is where the sprite is now
	this->updateAnimation(dt);
}
