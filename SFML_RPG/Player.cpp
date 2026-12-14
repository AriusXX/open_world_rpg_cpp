#include "Player.h"

namespace
{
	constexpr int FRAME_SIZE = 16;     // each frame on the sheet is 16x16 pixels
	constexpr float PIXEL_SCALE = 4.f; // draw every sheet pixel as a 4x4 block on screen
}

//Initializer functions
void Player::initAnimations()
{
	//                                  key           sec/frame  col row frames  width       height
	this->animationComponent->addAnimation("IDLE",       0.25f,   0,  0,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_DOWN",  0.12f,   0,  1,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_UP",    0.12f,   0,  2,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_LEFT",  0.12f,   0,  3,  4,  FRAME_SIZE, FRAME_SIZE);
	this->animationComponent->addAnimation("WALK_RIGHT", 0.12f,   0,  4,  4,  FRAME_SIZE, FRAME_SIZE);

	// Show the first idle frame right away instead of the whole sheet
	this->animationComponent->play("IDLE", 0.f);
}


//Constructors and Destructors
Player::Player(float x, float y, sf::Texture& textureSheet)
{
	this->setTexture(textureSheet);
	this->sprite.setScale({ PIXEL_SCALE, PIXEL_SCALE });
	this->setPosition(x, y);

	this->createMovementComponent(300.f);
	this->createAnimationComponent();
	this->initAnimations();
}

Player::~Player()
{
}


//Functions
void Player::updateAnimation(const float& dt)
{
	const sf::Vector2f& velocity = this->movementComponent->getVelocity();

	if (velocity.x == 0.f && velocity.y == 0.f)
		this->animationComponent->play("IDLE", dt);
	else if (std::abs(velocity.x) > std::abs(velocity.y))  // mostly sideways
		this->animationComponent->play(velocity.x < 0.f ? "WALK_LEFT" : "WALK_RIGHT", dt);
	else                                                    // mostly up/down
		this->animationComponent->play(velocity.y < 0.f ? "WALK_UP" : "WALK_DOWN", dt);
}

void Player::update(const float& dt)
{
	this->movementComponent->update(dt);
	this->updateAnimation(dt);
}
