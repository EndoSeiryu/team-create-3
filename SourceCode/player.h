#pragma once
#include"../GameLib/game_lib.h"
#include"Collision.h"
class Player
{
public:
	Player();
	~Player();
	void Update(float elapsedTime);      
	void Landed(float groundY);
	void CutJump();
	void UpdateAnimation(float elapsedTime);
	void Render();
	static void LoadSprites();                 //初期化時に1回
	static void ReleaseSprites();
	void MoveX(float elapsedTime) { pos.x += velocity.x * elapsedTime; }
	void MoveY(float elapsedTime) { pos.y += velocity.y * elapsedTime; }
	//void HitHead(float ceilingY);                 //天井にぶつかった

	//VECTOR2 GetHitSize() const { return hitSize; }
	//VECTOR2 GetHitCenter() const { return VECTOR2(pos.x, pos.y - hitSize.y * 0.5f); }
	float GetVelocityX() const { return velocity.x; }
	VECTOR2 GetPos() const { return pos; }
	float GetDirection() const { return Direction; }
	float GetVelocityY() const { return velocity.y; }
	int GetHp() const { return hp; }
	void SetPos(const VECTOR2& p) { pos = p; }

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
	enum AnimId
	{
		AnimIdle,						  //8コマ
		AnimWalk,						  //10コマ
		AnimRun,						  //10コマ
		AnimJump,						  //4コマ
		AnimFall,						  //5コマ
		AnimMax
	};
	struct AnimInfo
	{
		int   frameCount;				  //コマ数
		float frameTime;				  //1コマの時間(秒)
		bool  loop;						  //ループするか(falseなら最後のコマで止まる)
	};
	static const AnimInfo animInfo[AnimMax];
	static GameLib::Sprite* animSpr[AnimMax];	//アニメごとの画像

	void SetAnim(AnimId id);

	AnimId  anim;						  //今のアニメ
	int     frameIndex;					  //今のコマ番号
	float   animaTimer;					  //アニメーションタイマー
	VECTOR2 scale;						  //スケール(向きで符号が変わる)
	VECTOR2 baseScale;					  //基本スケール
	VECTOR2 texPos;						  //画像の切り出し位置
	VECTOR2 texSize;					  //1コマの大きさ
	VECTOR2 pivot;						  //基準点(足元)
	VECTOR4 colorA;						  //色、アルファ
	float stillDim;						  //色の明るさ
	float stillAlpha;					  //透明度

	//VECTOR2 hitSize;                              //当たり判定の大きさ(ワールド座標)
};