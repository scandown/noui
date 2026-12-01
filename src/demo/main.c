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

		Event checkbox = {.type = CHECKBOX,
				  .width = 30,
				  .height = 30

		};
		Event tab = {.type = TAB};

		Event scrollbar = {.type = SCROLLBAR,
				   .width = 80,
				   .height = 30,
				   .gizmo_width = 30,//scrollbar.width,
				   .gizmo_height = scrollbar.height
		};

		static int val = 0;

		event_add(window);

		event_add(text_box);
		event_add(scrollbar);
		Event check = event_add(checkbox);
		if (check.clicked) {
			event_add(tab);
			if (event_add(checkbox).clicked) {
				event_add(tab);
				event_add(scrollbar);
				checkbox.clicked = val;
				val = event_add(checkbox).clicked;
				event_add(tab);
			}
			event_add(checkbox);
			event_add(tab);
		}
		event_add(scrollbar);


		// drawing
		int i = 0;
		while (i < event_loop_number) {
			Color colour = RED;
			Color gizmo_colour = GREEN;
			Event *event = &event_array[i];
			switch (event->type) {
				case WINDOW:
					colour = GRAY;
					break;
				case CHECKBOX:
					if (event->clicked) {
						colour = LIGHTGRAY;
					} else {
						colour = DARKGRAY;
					}
					break;
				case TEXT_INPUT:
					colour = LIGHTGRAY;
					break;
				default:
					colour = RED;
					break;
			}


			DrawRectangle(event->pos[0],
					event->pos[1],
					event->width,
					event->height,
					colour);

			if (event->type == SCROLLBAR) {
				DrawRectangle(event->pos[0] + event->width * event->gizmo_x_percentage,
						event->pos[1] + event->height * event->gizmo_y_percentage,
						event->gizmo_width,
						event->gizmo_height,
						gizmo_colour);
			}

			if (event->type == TEXT_INPUT) {
				int font_size = event->height;
				int text_width = MeasureText(event->str.items, font_size);

				int text_offset = event->width - text_width;
				if (text_offset > 0) {
					text_offset = 0;
				}

				// cursor
				int cursor_width = 10;
				int cursor_height = event->height;
				Color cursor_colour = DARKGRAY;
				char str[event->str.count + event->cursor_x + 1];
				memset(str, 0, sizeof(str));
				strncpy(str, event->str.items, event->str.count + event->cursor_x);
				int x = MeasureText(str, font_size);

				// text
				int text_x = event->pos[0] + text_offset;


				int cursor_offset = 0;
				if (event->str.count-2 > 0) {
					char offset_string[-event->cursor_x + 1];
					char offset_string_reverse[-event->cursor_x + 1];
					memset(offset_string, 0, sizeof(offset_string));
					memcpy(offset_string, event->str.items + (event->str.count + event->cursor_x),
							-event->cursor_x);

					for (int i = 0; i < sizeof(offset_string); ++i) {
						offset_string_reverse[i] = offset_string[sizeof(offset_string) - 2 - i];
					}
					//printf("%s\n", offset_string);
					cursor_offset = MeasureText(offset_string_reverse, font_size);
				}


				BeginScissorMode(event->pos[0], event->pos[1], event->width, event->height);
				DrawText(event->str.items, text_x + cursor_offset, event->pos[1], font_size, BLACK);
				EndScissorMode();

				DrawRectangle(x + text_x + cursor_offset, event->pos[1], cursor_width, cursor_height, cursor_colour);


			}
			i++;

		}
		EndDrawing();
		event_end();


	}

	event_array_free();

	CloseWindow();

	return 0;
}
