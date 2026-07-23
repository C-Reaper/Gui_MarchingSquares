#include "/home/codeleaded/System/Static/Library/WindowEngine.h"
#include "/home/codeleaded/System/Static/Library/TransformedView.h"
#include "/home/codeleaded/System/Static/Library/PerlinNoise.h"

#define GRID_X  1000
#define GRID_Y  1000
float time_passed;
float Speed;
float* grid;
TransformedView tv;

unsigned int State_Get(unsigned int a,unsigned int b,unsigned int c,unsigned int d){
    return a | (b << 1U) | (c << 2U) | (d << 3U);
}
void MarchingSquare_RenderEdge(Vec2 p0,Vec2 p1,Pixel p){
    const Vec2 s0 = TransformedView_WorldScreenPos(&tv,p0);
    const Vec2 s1 = TransformedView_WorldScreenPos(&tv,p1);
    Line_RenderX(WINDOW_STD_ARGS,s0,s1,p,1.0f);
}
void MarchingSquare_Render(unsigned int bin,Vec2 a,Vec2 b,Vec2 c,Vec2 d,Pixel p){
    switch(bin){
        case 1:
            MarchingSquare_RenderEdge(d,a,p);
            break;
        case 2:
            MarchingSquare_RenderEdge(d,c,p);
            break;
        case 3:
            MarchingSquare_RenderEdge(a,c,p);
            break;
        case 4:
            MarchingSquare_RenderEdge(a,b,p);
            break;
        case 5:
            MarchingSquare_RenderEdge(d,b,p);
            break;
        case 6:
            MarchingSquare_RenderEdge(a,d,p);
            MarchingSquare_RenderEdge(b,c,p);
            break;
        case 7:
            MarchingSquare_RenderEdge(b,c,p);
            break;
        case 8:
            MarchingSquare_RenderEdge(b,c,p);
            break;
        case 9:
            MarchingSquare_RenderEdge(a,c,p);
            MarchingSquare_RenderEdge(b,d,p);
            break;
        case 10:
            MarchingSquare_RenderEdge(d,b,p);
            break;
        case 11:
            MarchingSquare_RenderEdge(a,b,p);
            break;
        case 12:
            MarchingSquare_RenderEdge(a,c,p);
            break;
        case 13:
            MarchingSquare_RenderEdge(d,c,p);
            break;
        case 14:
            MarchingSquare_RenderEdge(d,a,p);
            break;
        default:
            break;
    }
}

void Setup(AlxWindow* w){
	tv = TransformedView_Make(
		(Vec2){ GetWidth(),GetHeight() },
		(Vec2){ 0.0f,0.0f },
		(Vec2){ 1.0f,1.0f },
		(float)GetWidth() / (float)GetHeight()
	);

    AlxFont_Resize(&window.font,32,32);
    Random_Set(Time_Nano());
    PerlinNoise_Permutations_Init();

    grid = (float*)malloc(sizeof(float) * GRID_X * GRID_Y);
    memset(grid,0,sizeof(float) * GRID_X * GRID_Y);

    time_passed = 0.0f;
    Speed = 1.0f;

    PerlinNoise_Offset_Set(1);
    PerlinNoise_Persistance_Set(100.0f);
}

void Update(AlxWindow* w){
    if(Stroke(ALX_KEY_W).DOWN) Speed *= 1.01f;
    if(Stroke(ALX_KEY_S).DOWN) Speed *= 0.99f;

    tv.ZoomSpeed = (float)w->ElapsedTime;
	TransformedView_HandlePanZoom(&tv,window.Strokes,GetMouse());
	TransformedView_Output(&tv,(Vec2){ GetWidth(),GetHeight() });

    time_passed += Speed * w->ElapsedTime;

    //for (unsigned int y = 0; y < GRID_Y; y += 1U) {
    //    for (unsigned int x = 0; x < GRID_X; x += 1U) {
    //        const unsigned int i = y * GRID_X + x;
    //        grid[i] = 0.5 * PerlinNoise_3D_Get(x,y,time_passed) + 0.5;
    //    }
    //}

	Clear(BLACK);

    const Vec2 tl = TransformedView_ScreenWorldPos(&tv,(Vec2){ 0.0f,0.0f });
	const Vec2 br = TransformedView_ScreenWorldPos(&tv,(Vec2){ GetWidth(),GetHeight() });
	
	for(int i = (int)F32_Floor(tl.y) - 1;i<(int)F32_Ceil(br.y);i++){
		for(int j = (int)F32_Floor(tl.x) - 1;j<(int)F32_Ceil(br.x);j++){
			if(j<=0 || j>=GRID_X + 1 || i<=0 || i>=GRID_Y + 1) continue;
            
            const unsigned int ind = i * GRID_X + j;
            grid[ind] = 0.5 * PerlinNoise_3D_Get(j,i,time_passed) + 0.5;

			const Vec2 bg_p = TransformedView_WorldScreenPos(&tv,(Vec2){ j,i });
			const Vec2 bg_d = TransformedView_WorldScreenLength(&tv,(Vec2){ 1.0f,1.0f });
            const float l = (float)grid[ind];
			RenderRect(bg_p.x,bg_p.y,bg_d.x + 1,bg_d.y + 1,Pixel_toRGBA(l,l,l,1.0f));

            const Vec2 a = { j + 0.5f,i + 0.0f };
            const Vec2 b = { j + 1.0f,i + 0.5f };
            const Vec2 c = { j + 0.5f,i + 1.0f };
            const Vec2 d = { j + 0.0f,i + 0.5f };

            const int ind00 = (i + 0) * GRID_X + (j + 0);
            const int ind10 = (i + 1) * GRID_X + (j + 0);
            const int ind01 = (i + 0) * GRID_X + (j + 1);
            const int ind11 = (i + 1) * GRID_X + (j + 1);

            const unsigned int out = State_Get(
                (unsigned int)roundf(grid[ind00]),
                (unsigned int)roundf(grid[ind10]),
                (unsigned int)roundf(grid[ind01]),
                (unsigned int)roundf(grid[ind11])
            );

            MarchingSquare_Render(out,a,b,c,d,RED);
		}
	}

    const Vec2 bg_r_p = TransformedView_WorldScreenPos(&tv,(Vec2){ 0.0f,0.0f });
	const Vec2 bg_r_d = TransformedView_WorldScreenLength(&tv,(Vec2){ GRID_X,GRID_Y });
    RenderRectWire(bg_r_p.x,bg_r_p.y,bg_r_d.x,bg_r_d.y,WHITE,1.0f);

    CStr_RenderAlxFontf(WINDOW_STD_ARGS,GetAlxFont(),0.0f,0.0f,RED,(unsigned char*)"Speed: %f",Speed);
}

void Delete(AlxWindow* w){
    if(grid){
        free(grid);
        grid = NULL;
    }
}

int main(){
    if(Create("Marching Squares",1800,1000,1,1,Setup,Update,Delete))
        Start();
    return 0;
}