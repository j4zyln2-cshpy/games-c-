#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

constexpr int WIDTH = 80;
constexpr int HEIGHT = 24;
constexpr int PADDLE_H = 4;

using namespace std;

struct Paddle {
    int x;
    float y;
    int score = 0;
    
    Paddle(int px, float py, int pscore = 0) 
       : x(px), y(py), score(pscore) {}
};

struct Ball {
	float x = 0.0f; 
	float y = 0.0f; 
	float vx = 0.0f; 
	float vy = 0.0f;
	
	Ball() = default;
	Ball(float bx, float by, float bvx, float bvy)
	    : x(bx), y(by), vx(bvx), vy(bvy) {} 
};

#ifdef _WIN32
void setCursorTopLeft(){
	COORD pos = {0, 0};
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hideCursor(){
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = false; 
	SetConsoleCursorInfo(h, &info);
}

bool keyDown(int vk){
	return (GetAsyncKeyState(vk) & 0x8000) != 0; //?? the hell are u even coding bud //idk lmao
}
#endif

void resetBall(Ball& ball, int dir){
	ball.x = WIDTH / 2.0f;
	ball.y = HEIGHT / 2.0f;
	ball.vx = 28.0f * dir;
	ball.vy = (dir > 0 ? 12.0f: -12.0f);
}

int main(){
	system("title Pong");
#ifdef _WIN32
    hideCursor();
#endif

    Paddle left{2, HEIGHT / 2.0f - PADDLE_H / 2.0f};
    Paddle right{WIDTH - 3, HEIGHT / 2.0f - PADDLE_H / 2.0f};
    Ball ball{};
    resetBall(ball, 1);
    
    auto prev = chrono::steady_clock::now(); //clock on now? yeah baby
    bool running = true;
    
    while (running){
    	auto now = chrono::steady_clock::now();
    	float dt = chrono::duration<float>(now - prev).count();
    	prev = now;
    	if (dt > 0.05f) dt = 0.05f;
    	
    	constexpr float paddleSpeed = 26.0f;
#ifdef _WIN32
        if (keyDown('W')) left.y-= paddleSpeed * dt;
        if (keyDown('S')) left.y += paddleSpeed * dt;
        if (keyDown(VK_UP)) right.y-= paddleSpeed * dt;
        if (keyDown(VK_DOWN)) right.y+= paddleSpeed * dt;
        if (keyDown(VK_ESCAPE)) running = false;
#endif
        left.y= max(1.0f, min(left.y, static_cast<float>(HEIGHT - 1 - PADDLE_H)));
        right.y= max(1.0f, min(right.y, static_cast<float>(HEIGHT - 1- PADDLE_H)));
        
        ball.x += ball.vx * dt;
        ball.y += ball.vy * dt;
        
        if (ball.y <= 1.0f){
        	ball.y = 1.0f;
        	ball.vy = abs(ball.vy);
		} else if (ball.y >= HEIGHT - 2.0f){
			ball.y = HEIGHT - 2.0F;
			ball.vy = -abs(ball.vy);
		}
		
		int bx = static_cast<int>(round(ball.x));
		int by = static_cast<int>(round(ball.y));
		if (bx <= left.x + 1 && ball.vx < 0.0f){
			if (by >= static_cast<int>(left.y) && by < static_cast<int>(left.y) + PADDLE_H){
				float rel = (ball.y - (left.y + PADDLE_H / 2.0f)) / (PADDLE_H / 2.0f);
				ball.vy = rel * 24.0f;
				ball.vx = abs(ball.vx) * 1.06f;				
			}
		}
		
		if (bx >= right.x - 1 && ball.vx > 0.0f){
			if (by >= static_cast<int>(right.y) && by < static_cast<int>(right.y) + PADDLE_H){
				float rel = (ball.y - (right.y + PADDLE_H / 2.0f)) / (PADDLE_H / 2.0f);
				ball.vx = -abs(ball.vx) * 1.06f;
				ball.vy = rel * 24.0f;
			}
		}
		
		if (ball.x < 0.0f){
			right.score++;
			resetBall(ball, 1);
		} else if (ball.x >= WIDTH){
			left.score++;
			resetBall(ball, -1);
		}
		
		string frame;
		frame.reserve((WIDTH + 2) * (HEIGHT + 2));
		frame += "P1 (W/S): " + to_string(left.score) + "    | P2 (Up/Down): " + to_string(right.score) + "    | ESC: Salir\n";
		
		for(int y = 0; y < HEIGHT; ++y){
			for (int x = 0; x < WIDTH; ++x){
				bool isBorder = (y == 0 || y == HEIGHT - 1);
				bool isNet = (x == WIDTH/2) && (y % 2 == 0);
				bool isLeftPaddle = (x == left.x) && (y >= left.y && y < left.y+ PADDLE_H);
				bool isRightPaddle = (x == right.x) && (y >= right.y && y < right.y+ PADDLE_H);
				bool isBall = (x == bx && y == by);
				if (isBall) frame += 'O';
				else if (isLeftPaddle || isRightPaddle) frame += '|';
				else if (isBorder) frame += '-';
				else if (isNet) frame += '#';
				else {
					frame += ' ';
				}
			}
			frame += '\n';
		}
#ifdef _WIN32
       setCursorTopLeft();
#endif
    cout << frame << flush;
    this_thread::sleep_for(chrono::milliseconds(16));
	}
	return 0;
}
