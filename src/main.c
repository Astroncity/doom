#include "raylib.h"
#include "defs.h"
#include <stdio.h>

#define MAP_SIZE 5

typedef struct Segment {
	v2 a;
	v2 b;
	Color c;
} Segment;

typedef struct BpsNode BpsNode; 
typedef struct BpsNode {
	Segment plane;	
	BpsNode* left;
	BpsNode* right;
} BpsNode;

void draw_seg(Segment* s, char label) {
	char label_str[2] = {label, 0};
	printf("%s\n", label_str);

	DrawLineEx(s->a, s->b, 4, s->c);
	DrawText(label_str, s->a.x, s->a.y, 28, RED);
	label_str[0] = ++label;
	DrawText(label_str, s->b.x, s->b.y, 28, RED);
}


v2 getIntersection(Segment l1, Segment l2, bool* hit_out) {
	const f32 x1 = l1.a.x; 
	const f32 y1 = l1.a.y; 
	const f32 x2 = l1.b.x; 
	const f32 y2 = l1.b.y; 

	const f32 x3 = l2.a.x; 
	const f32 y3 = l2.a.y; 
	const f32 x4 = l2.b.x; 
	const f32 y4 = l2.b.y; 

	const f32 den = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4); 
	if (den == 0) {
		*hit_out = false;
		return (v2){0};
	}

	const f32 t_num = (x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4);
	const f32 u_num = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3));

	const f32 t = t_num / den;
	const f32 u = u_num / den;

	if (!(t >= 0 && t <= 1 && u >= 0 && u <= 1)) {
		*hit_out = false;
		return (v2){0};
	}

	*hit_out = true;
	v2 out;
	out.x = x1 + t * (x2 - x1);
	out.y = y1 + t * (y2 - y1);
	return out;
}

// BpsNode construct_tree(Segment* map, Segment plane, usize total_segs) {
// 	BpsNode root = {plane, NULL, NULL};   
// 	for(usize i = 0; i < total_segs; i++) {
//
// 	}
// }


void draw_map(Segment map[MAP_SIZE]) {
	char label = 'A';

	for (usize i = 0; i < MAP_SIZE; i++) {
		Segment* s = &map[i];
		draw_seg(s, label);
		label += 2;

		for(usize j = 0; j < MAP_SIZE; j++) {
			if (i == j) continue;
			bool hit; 
			v2 pos = getIntersection(*s, map[j], &hit);
			if (!hit) continue;

			DrawCircleV(pos, 8, RED);
		}
	}
}


void input_segs(Segment map[MAP_SIZE]) {

	static usize count = 0;
	static bool placing = false;
	static v2 a;

	if (count > MAP_SIZE - 1) return;

	if(placing) {
		DrawLineEx(a, GetMousePosition(), 4, WHITE);
	}

	if(IsMouseButtonPressed(0)) {
		if (!placing) {
			a = GetMousePosition();
			placing = true;
		}
		else {
			map[count] = (Segment){a, GetMousePosition(), WHITE};			
			count++;
			placing = false;
		}
	}
}

Segment map[MAP_SIZE];


int main(void) {
	InitWindow(1920, 1080, "doomers");
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);

		draw_map(map);
		input_segs(map);

		EndDrawing();
	}

	return 0;
}
