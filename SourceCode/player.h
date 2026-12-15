#pragma once
#include"../GameLib/game_lib.h"

class Player
{
public:
	Player();
	~Player();
	void Update(float elapsedTime);      
	void Landed(float groundY);
	void CutJump();
	void UpdateAnimation(float elapsedTime, float texWidth);
	VECTOR2 GetPos() const { return pos; }
	int GetHp() { return hp; }
private:
	//-------プレイヤーのステータス-------
	int hp;								  //プレイヤーの体力
	int maxHp;							  //プレイヤーの最大HP
	int attack;							  //プレイヤーの攻撃力
										  
	//-------プレイヤーの移動、座標関係---------	     
	VECTOR2 pos;						  //プレイヤーの座標
	VECTOR2 velocity;                    //速度
	float speedX;                        //横移動速度
	float gravity;                       //重力加速度
	float jumpPower;                     //ジャンプの初速
	float maxFallSpeed;                  //落下速度の上限
	int   canJumpCount;                  //ジャンプ可能回数(最大)
	int   jumpCount;                     //今使ったジャンプ回数
	bool  isGround;                      //接地しているか
	float Direction;                     //向き(1:右 / -1:左)
										  
	//-------コンボ関係---------						     
	int combo;							  //現在のコンボ数、プレイヤーのステータス表示で出す
	float comboTimer;					  //コンボが減少するまでのタイマー
										  
	//-------攻撃関係-------						  
	float atkInterval;					  //コンボ中の攻撃クールタイム
	float atkrange;				   		  //攻撃判定範囲
	float atkCool;						  //1コンボ1コンボの間隔
										  
	//--------被ダメージ関係--------					   
	float invincible;					  //敵無敵時間
	bool isInvincible;					  //敵が無敵かどうか

	//--------描画関係--------			    
	VECTOR2 scale;						  //スケール
	VECTOR2 baseScale;					  //生成時の基本スケール
	VECTOR2 texPos;						  //画像の切り出し位置
	VECTOR2 texSize;					  //画像サイズ
	VECTOR2 pivot;						  //基準点
	VECTOR4 colorA;						  //色、アルファ
	int sprNo;							  //画像の番号
	int frameCount;						  //画像のコマ数
	float frameTime;					  //1コマの時間
	float animaTimer;					  //アニメーションタイマー
	float texWidth;						  //コマ送りの一コマの横幅
	float stillDim;						  //色の明るさ
	float stillAlpha;					  //透明度

	enum
	{
		sprNormal = 0,					  //攻撃1,2,3、壁のぼり1,2,3,4、崖つかまり1,2,3
		sprBow	  = 1,					  //弓画像
		sprCombat = 2,					  //格闘画像
		
		sprMax							  //スプライト数
	};
	static GameLib::Sprite* spr[sprMax];  //敵の画像スプライト

};