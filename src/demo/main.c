#include <stdio.h>
#include <raylib.h>
#define NOUI_IMPLEMENTATION
#include "../noui.h"

#define SCR_WIDTH 800
#define SCR_HEIGHT 800

int main() {

	InitWindow(SCR_WIDTH, SCR_HEIGHT, "UI demo");

	NOUI_init();

	Color bg_colour = BLACK;
	while (!WindowShouldClose()) {
		event_start(GetFrameTime());

		ClearBackground(bg_colour);

		BeginDrawing();

		char *word = "Hello, Sailour";

		int font_height = 30;
		int font_width = MeasureText(word, font_height);

		DrawText(word, (SCR_WIDTH - font_width) / 2,
			(SCR_HEIGHT - font_height)/2, font_height, WHITE);


		Global_config.pressed_key = GetCharPressed();
		if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
			Global_config.pressed_key = NOUI_BACKSPACE;
		} else if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
			Global_config.pressed_key = NOUI_KEY_LEFT;
		} else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
			Global_config.pressed_key = NOUI_KEY_RIGHT;
		}

		Event window = {.type = WINDOW,
				.pos = {0, 0},
				.width = 800,
				.height = 800
		};

		Event text_box = {.type = TEXT_INPUT,
				.width = 180,
				.height = 30
		};
		Event end = {.type = END};

		Event checkbox = {.type = CHECKBOX,
				  .width = 30,
				  .height = 30
		};
		Event button = {.type = BUTTON,
				  .width = 60,
				  .height = 30

		};
		Event tab = {.type = TAB};
		Event tab_close = {.type = TAB_CLOSE};

		Event scrollbar = {.type = SCROLLBAR,
				   .width = 80,
				   .height = 30,
				   .gizmo_width = 30,//scrollbar.width,
				   .gizmo_height = scrollbar.height
		};

		static float val = 0;

		int player_x = val * SCR_WIDTH;

		DrawRectangle(player_x, 0, 100, 100, RED);

		current_section = 0;
		int win_index = event_add(window).event_index;

		Vector2 mPos = GetMousePosition();
		bool mkey = IsKeyDown(KEY_M);
		if (mkey) {
			event_array[win_index].pos[0] = mPos.x;
			event_array[win_index].pos[1] = mPos.y;
		}
		SECTION_WIDTH = 400;
		column_num = 0;
		column_amount = 1;
		if (event_add_text(button, "Window Info").clicked) {
			event_add(tab);
			event_add_text(checkbox, "Position");
			event_add_text(checkbox, "Size");
			event_add(tab_close);
		}
		if (event_add_text(button, "Test Buttons").clicked) {
			column_amount = 3;
			event_add(tab);
			column_num = 1;
			event_add_text(button, "Button 1");
			event_add_text(button, "Button 3");
			column_num = 2;
			event_add_text(button, "Button 2");
			event_add_text(button, "Button 4");
			event_add(tab_close);
			column_num = 0;
			event_add_text(button, "Text: Test Buttons 1");
			event_add_text(button, "Text: Test Buttons 2");
			column_amount = 1;
		}

		if (event_add_text(button, "Tree and Text").clicked) {
			event_add(tab);
			column_amount = 2;

			event_add(tab_close);
		}


		// Subsections actually should split section size into
		// subsection_amount sections

		// --------------------------
		// |	Full TAB (Size 200) |
		// --------------------------
		// |    Sub 1    |   Sub 2  |
		// | C1   | C2   |C1 |C2 |C3|
		// |      |      |   |   |  |
		// |      |      |   |   |  |
		// |      |      |   |   |  |
		// --------------------------






		// memset all other column heights from column num
		// to last column nums height
		// keep track of highest y ?
		// change of column amount will cause every column height
		// to be set to highest one



		// event contains a struct which holds every function pointer
		// e.g.
		// draw_rectangle(Event *)
		// on_hover(Event *)
		// on_click(Event *)
		// on_release(Event *)
		// 
		// maybe add void *data and
		// format to event struct
		// so that function callbacks can have custom
		// data


		// for subsections
		// let width be changed so that
		// you can have two subsections
		// then below it one subsection that is 
		// the same size as the two above it




		// drawing
		event_add(end);
		event_render();
		EndDrawing();
		event_end();


	}

	event_array_free();

	CloseWindow();

	return 0;
}
