#include "raylib.h"
#include "raymath.h"
#include <bits/stdc++.h>
using namespace std;
#define GRAVITY 32.0f
Vector2 rot;
float ft;
float WindowWidth;
float windowHeight;
short rodzaj = 0;
typedef struct {
    Vector3 pos;
    Vector3 vel;
    int gpx;
    int gpy;
    int gpz;
    float angl;
    float up;
} Player;
short noise[200][200];
short blocki[200][200][200];
Color rozdzaje[6]{
    Color{255, 0, 0, 255},
    Color{255, 255, 0, 255},
    Color{255, 0, 255, 255},
    Color{0, 255, 0, 255},
    Color{0, 0, 255, 255},
    Color{ 255, 161, 0, 255 }
};
static Player gracz ={0};

int main(){
    for(int x = 0; x < 200; x++){
        noise[x][0] = 1;
        noise[x][199] = 1;
        noise[0][x] = 1;
        noise[199][x] = 1;
    }
    for(int x = 1; x < 199; x++){
        for(int y = 1; y < 199; y++){
            noise[x][y] = noise[x][y-1]+noise[x-1][y];
            noise[x][y] /= 2;
            noise[x][y] += abs(random()%3)-1;
            if(noise[x][y] <= 1){
                noise[x][y] = 1;
            }
        }
    }
    for(int x = 0; x < 200; x++){
        for(int z = 0; z < 200; z++){
            for(int y = 0; y < noise[x][z]; y++){
                blocki[x][y][z] = 2;
                if(random()%5 == 0){
                    blocki[x][y][z] = 5;
                }
            }
            blocki[x][noise[x][z]][z] = 1;
            blocki[x][noise[x][z]+1][z] = 1;
            blocki[x][noise[x][z]+2][z] = 1;
            blocki[x][noise[x][z]+3][z] = 3;
        }
    }
    gracz.pos.y = 100;
    gracz.pos.x = 10;
    gracz.pos.z = 10;
    Camera camera = { 0 };
    camera.position = gracz.pos; // Camera position
    camera.target = (Vector3){ 0.0f, 10.0f, 10.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 90.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;   
    WindowWidth = GetScreenWidth();
    windowHeight = GetScreenHeight();
    SetTargetFPS(60);
    InitWindow(WindowWidth, windowHeight, "gra");
    //HideCursor();
    DisableCursor();
    while(!WindowShouldClose()){
        // stale
        ft = GetFrameTime();
        gracz.gpx = int((gracz.pos.x +1)/2);
        gracz.gpy = int((gracz.pos.y +1)/2);
        gracz.gpz = int((gracz.pos.z +1)/2);
        rot = GetMouseDelta();
        //obracanie sie
        rot.x = rot.x/1000;
        gracz.angl += PI*2*rot.x;
        if(gracz.angl > 2*PI){
            gracz.angl = gracz.angl - PI - PI;
        }
        if(gracz.angl < 0){
            gracz.angl = gracz.angl + PI + PI;
        }
        rot.y = rot.y/2000;
        gracz.up -= PI*2*rot.y;
        if(gracz.up > PI*3/8){
            gracz.up = PI*3/8;
        }
        if(gracz.up < -PI*3/8){
            gracz.up = -PI*3/8;
        }
        //poruszanie się (xz)
        int dirfb = IsKeyDown(KEY_W)- IsKeyDown(KEY_S);
        int dirlr = -IsKeyDown(KEY_A) + IsKeyDown(KEY_D);
        gracz.vel.x = 0;
        gracz.vel.z = 0;
        gracz.vel.x += dirfb*cos(gracz.angl)*10;
        gracz.vel.z += dirfb*sin(gracz.angl)*10;
        gracz.vel.x -= dirlr*sin(gracz.angl)*10;
        gracz.vel.z += dirlr*cos(gracz.angl)*10;
        //grawitacja
        gracz.vel.y -= GRAVITY*ft;
        if(gracz.vel.y < -100){
            gracz.vel.y = -100;
        }
        //budowanie
        //wybur narzdzia
        if(IsKeyDown(KEY_ONE)){
            rodzaj = 1;
        }
        if(IsKeyDown(KEY_GRAVE)){
            rodzaj = 0;
        }
        if(IsKeyDown(KEY_TWO)){
            rodzaj = 2;
        }
        if(IsKeyDown(KEY_THREE)){
            rodzaj = 3;
        }
        if(IsKeyDown(KEY_FOUR)){
            rodzaj = 4;
        }
        //niszcznie
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            float radius = 10;
            Ray promien = { 0 };
            RayCollision kolizja = { 0 };
            bool znaleziono = false;
            float najblizszy = 9999999.0f;
            int xp;
            int yp;
            int zp;
            promien = GetMouseRay(Vector2{GetScreenWidth()/2.0f, GetScreenHeight()/2.0f}, camera);
            for(int x = gracz.gpx - radius; x <= gracz.gpx + radius; x++){
                for(int y = gracz.gpy - radius; y <= gracz.gpy + radius; y++){
                    for(int z = gracz.gpz - radius; z <= gracz.gpz + radius; z++){
                        if(blocki[x%200][y%200][z%200]){
                            kolizja = GetRayCollisionBox(promien, BoundingBox{Vector3{x*2.0f+1, y*2.0f+1, z*2.0f+1}, Vector3{x*2.0f-1, y*2.0f-1, z*2.0f-1}});
                            if(kolizja.hit){
                                najblizszy = min(najblizszy, kolizja.distance);
                                znaleziono =true;
                                if(najblizszy == kolizja.distance){
                                    xp = x;
                                    yp = y;
                                    zp = z;
                                }
                            }
                        }
                    }
                }
            }
            if(znaleziono){
                blocki[xp][yp][zp] = 0;
            }
        }
        //reset
        if(IsKeyPressed(KEY_R)){
            gracz.pos = Vector3{10, 50, 10};
        }
        //kolizje
        //dol
            if(blocki[gracz.gpx][gracz.gpy][gracz.gpz] != 0|| blocki[gracz.gpx][gracz.gpy-1][gracz.gpz] != 0){
                gracz.vel.y = 10;
            }
            if(blocki[gracz.gpx][gracz.gpy-2][gracz.gpz] != 0){
                if(gracz.vel.y < 0 && gracz.pos.y <= gracz.gpy*2+0.25){
                    gracz.vel.y = 0;
                    gracz.pos.y = (gracz.gpy)*2.0f;
                }
            }
            //skok
            if(gracz.vel.y == 0 && IsKeyDown(KEY_SPACE)){
                gracz.vel.y = 15;
            }
        // boki
            if(blocki[gracz.gpx][gracz.gpy][gracz.gpz] == 0 && blocki[gracz.gpx][gracz.gpy-1][gracz.gpz] == 0){
                if(blocki[int((gracz.pos.x+gracz.vel.x*ft+1)/2)][gracz.gpy][gracz.gpz] != 0 || blocki[int((gracz.pos.x+gracz.vel.x*ft+1)/2)][gracz.gpy-1][gracz.gpz] != 0){
                    gracz.vel.x = 0;
                }
                if(blocki[gracz.gpx][gracz.gpy][int((gracz.pos.z+gracz.vel.z*ft+1)/2)] != 0 || blocki[gracz.gpx][gracz.gpy-1][int((gracz.pos.z+gracz.vel.z*ft+1)/2)] != 0){
                    gracz.vel.z = 0;
                }
                if(blocki[int((gracz.pos.x+gracz.vel.x*ft+1)/2)][gracz.gpy][int((gracz.pos.z+gracz.vel.z*ft+1)/2)] != 0 || blocki[int((gracz.pos.x+gracz.vel.x*ft+1)/2)][gracz.gpy-1][int((gracz.pos.z+gracz.vel.z*ft+1)/2)] != 0){
                    gracz.vel.x = 0;
                    gracz.vel.z = 0;
                }
            }
        //gora
            
        
        //finalizowanie ruchu
        gracz.pos = Vector3{gracz.pos.x + gracz.vel.x*ft, gracz.pos.y + gracz.vel.y*ft, gracz.pos.z + gracz.vel.z*ft};
        camera.position = gracz.pos;
        camera.target = Vector3Add(gracz.pos , Vector3{1*(cos(gracz.angl)*cos(gracz.up))/2, 1*sin(gracz.up), 1*sin(gracz.angl)*cos(gracz.up)/2});
        BeginDrawing();
        ClearBackground(SKYBLUE);
        BeginMode3D(camera);
        for(int x = (gracz.gpx - 20); x < (gracz.gpx + 20); x++){
            for(int y = 0; y < 200; y++){
                for(int z = (gracz.gpz - 20); z < (gracz.gpz+20); z++){
                    if(blocki[x][y][z] != 0){
                        if(!(blocki[x-1][y][z] != 0 && blocki[x+1][y][z] != 0 && blocki[x][y-1][z] != 0 &&blocki[x][y+1][z] != 0 &&blocki[x][y][z-1] != 0 &&blocki[x][y][z+1] != 0)){
                            DrawCube(Vector3{float(x)*2,float(y)*2,float(z)*2}, 1.9999, 1.9999, 1.9999, rozdzaje[blocki[x][y][z]]);
                            DrawCubeWires(Vector3{float(x)*2,float(y)*2,float(z)*2}, 2, 2, 2, BLACK);
                        }

                    }
                }
            }
        }
        DrawSphere(camera.target, 1, PURPLE);
        EndMode3D();
        DrawText(TextFormat("X: %i Y: %i Z: %i", int((gracz.pos.x +1)/2), int((gracz.pos.y +1)/2) , int((gracz.pos.z +1)/2)), 10, 30, 20, BLACK);
        DrawText(TextFormat("Xt: %f Yt: %f Zt: %f", camera.target.x , camera.target.y, camera.target.z), 10, 60, 20, BLACK);
        DrawText(TextFormat("angl: %f up: %f", gracz.angl, gracz.up), 10, 90, 20, BLACK);
        DrawText(TextFormat("Rodzaj blocku: %i", rodzaj), 10, 120, 20, BLACK);
        DrawCircle(GetScreenWidth()/2,GetScreenHeight()/2,10,RED);
        DrawFPS(10, 150);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}