#include "player.h"

Player::Player()
{
	hp = 100;
	maxHp = hp;
	attack = 5;
	pos = VECTOR2(0, 0);
	speedX = 5.0f;
	canJumpCount = 1;
	Direction = 0;
	atkCool = 0;
	atkInterval = 0;
	atkrange = 0;
	combo = 0;
	comboTimer = 0.0f;
	invincible = 4.0f;
	isInvincible = true;
	//描画関係
	scale = VECTOR2(1, 1);			
	baseScale = VECTOR2(1, 1);		
	texPos = VECTOR2(1, 1);			
	texSize = VECTOR2(1, 1);		
	pivot = VECTOR2(1, 1);			
	colorA = VECTOR4(1, 1, 1, 1);	
	sprNo=0;						
	frameCount=0;					
	frameTime=0.3f;			
	animaTimer=0.0f;				
	texWidth=24.0f;					
	stillDim=0.0f;					
	stillAlpha=0.0f;				
} 
//コマ送り
void Player::UpdateAnimation(float elapsedTime, float texWidth)
{
	animaTimer += elapsedTime;
	if (animaTimer >= frameTime)		//frameTime（一コマの時間)に到達したら
	{
		texPos.x += texWidth;			//コマの横幅分画像を進める
		animaTimer = 0.0f;
		if (texPos.x >= texWidth * frameCount) { texPos.x = 0; }
	}
}