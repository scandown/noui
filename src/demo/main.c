#include <stdio.h>
#include <raylib.h>
#define NOUI_IMPLEMENTATION
#include "../noui.h"

#define SCR_WIDTH 800
#define SCR_HEIGHT 800

int main() {

	InitWindow(SCR_WIDTH, SCR_HEIGHT, "UI demo");

	NOUI_init();


#if(0)
	String_Dynamic s = {0};

	DA_APPEND_STR(&s, "hi", strlen("hi"));
	int insert_iterations = 10;
	for (int i = 0; i < insert_iterations; ++i) {
		char str[2] = {0};
		str[0] = '0' + i;
		DA_INSERT_STR(&s, str, strlen(str), 1);
	}

	printf("%s\n", s.items);
	free(s.items);
	return 0;
#endif


	while (!WindowShouldClose()) {
		event_start(GetFrameTime());

		ClearBackground(BLACK);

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
				.width = 300,
				.height = 300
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
		event_add(window);

		event_add(text_box);
		event_add(text_box);
		val = event_add(scrollbar).gizmo_x_percentage;
		Event check = event_add(checkbox);
		if (check.clicked) {
			event_add(tab);
			if (event_add(checkbox).clicked) {
				event_add(tab);
				event_add(checkbox);
				event_add(tab_close);
			}
			event_add(checkbox);
			event_add(tab_close);
		}


		/*
		event_add(scrollbar);

		current_section = 1;
		Event check2 = event_add(checkbox);
		if (check2.clicked) {
			event_add(tab);
			if (event_add(checkbox).clicked) {
				event_add(tab);
				val = event_add(scrollbar).gizmo_x_percentage;
				event_add(tab_close);
			}
			event_add(checkbox);
			event_add(tab_close);
		}
		//event_add(checkbox);

		*/

		event_add(end);

		// drawing
		event_render();
		EndDrawing();
		event_end();


	}

	event_array_free();

	CloseWindow();

	return 0;
}
