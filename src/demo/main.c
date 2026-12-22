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
		Event dummy = {.type = DUMMY};

		Event button = {.type = BUTTON,
				  .width = 60,
				  .height = 30

		};
		Event tab = {.type = TAB};
		Event tab_close = {.type = TAB_CLOSE};
		Event end = {.type = DUMMY};

		Event scrollbar = {.type = SCROLLBAR,
				   .width = 80,
				   .height = 30,
				   .gizmo_width = 30,//scrollbar.width,
				   .gizmo_height = scrollbar.height
		};
		Event checkbox = {.type = CHECKBOX,
				  .width = 30,
				  .height = 30
		};

		Event border = {.type = BORDER};
		Event border_copy = {.type = BORDER_COPY};

		(void)tab;
		(void)tab_close;
		(void)button;
		(void)checkbox;
		(void)text_box;

		static float val = 0;

		int player_x = val * SCR_WIDTH;

		DrawRectangle(player_x, 0, 100, 100, RED);

		int win_index = event_add(window).event_index;

		Vector2 mPos = GetMousePosition();
		bool mkey = IsKeyDown(KEY_M);
		if (mkey) {
			event_array[win_index].pos[0] = mPos.x;
			event_array[win_index].pos[1] = mPos.y;
		}

		subsection_columns = 1;
		section_number = 0;
		current_row = 0;
		SECTION_WIDTH = SECTION_TOTAL_WIDTH;

		if (event_add_text(button, "Window Info").clicked) {
			event_add(tab);
			subsection_columns = 2;
			current_row = 0;
			event_add_text(button, "Position:");
			event_add_text(button, "Size:");
			event_add(tab_close);
			subsection_columns = 1;
		}

		if (event_add_text(button, "Test Buttons").clicked) {
			int pos_reset = event_add(dummy).pos[1];
			border.pos[1] = pos_reset;
			event_add(tab);
			subsection_columns = 3;
			current_row = 0;
			event_add(border);
			event_add_text(button, "Test Buttons 1:");
			event_add_text(button, "Test Buttons 2:");

			current_row = 1;
			event_add(border);
			event_add_text(button, "Button 1");
			event_add_text(button, "Button 3");

			current_row = 2;
			event_add(border);
			event_add_text(button, "Button 2");
			event_add_text(button, "Popup");

			current_row = 0;
			event_add(tab_close);
			subsection_columns = 1;
		}

		if (event_add_text(button, "Tree and Text").clicked) {
			int pos_reset = event_add(dummy).pos[1];
			SECTION_WIDTH = SECTION_TOTAL_WIDTH / 2;
			section_number = 0;
			current_row = 0;
			subsection_columns = 1;
			event_add(tab);

			if (event_add_text(button, "Test 1").clicked) {
				event_add(tab);
					if (event_add_text(button, "Test 1a").clicked) {
						event_add(tab);
						event_add_text(button, "Hello");
						event_add_text(button, "World");
						event_add(tab_close);
					}
					if (event_add_text(button, "Test 1b").clicked) {
						event_add(tab);
						event_add_text(button, "Button 1");
						event_add_text(button, "Button 2");
						event_add(tab_close);
					}
				event_add(tab_close);
			}

			if (event_add_text(button, "Test 2").clicked) {
				border.pos[1] = event_add(dummy).pos[1];
				event_add(tab);
				
				subsection_columns = 2;
				current_row = 0;
				event_add_text(button, "Button 3");
				event_add_text(button, "Button 5");
				event_add(border);
				current_row = 1;
				event_add_text(button, "Button 4");
				event_add_text(button, "Button 6");

				subsection_columns = 1;
				current_row = 0;
				event_add(tab_close);
			}

			if (event_add_text(button, "Test 3").clicked) {
				event_add(tab);

				event_add_text(checkbox, "Checkbox 1");
				event_add_text(checkbox, "Checkbox 2");
				event_add_text(checkbox, "Checkbox 3");

				event_add(tab_close);
			}
			
			border.pos[1] = pos_reset;
			event_add(border);
			section_number = 1;
			event_add_text(button, "Lorum ipsum...");

			event_add(tab_close);

		}



		// check event height hasn't exceeded max height
		// before increasing SECTION_WIDTH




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
