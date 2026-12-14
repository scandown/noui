#pragma once
// column start - column end (EVENT feature);
// defines how many columns they take up

#include <stdlib.h>
#include <string.h>


typedef enum {
	DUMMY = 0,
	WINDOW,
	CHECKBOX,
	BUTTON,
	RADIOBOX,
	SCROLLBAR,
	TEXT_INPUT,
	TEXT,
	TAB,
	TAB_CLOSE,
	END
} Event_Type;

typedef enum {
	NOUI_BACKSPACE = 8,
	NOUI_SPACE = 32,
	NOUI_A = 65,    NOUI_B, NOUI_C, NOUI_D, NOUI_E, NOUI_F, NOUI_G, NOUI_H,
	NOUI_I,	NOUI_J, NOUI_K, NOUI_L, NOUI_M, NOUI_N, NOUI_O, NOUI_P, NOUI_Q,
	NOUI_R,	NOUI_S, NOUI_T, NOUI_U, NOUI_V, NOUI_W, NOUI_X, NOUI_Y, NOUI_Z,

	NOUI_KEY_RIGHT = 262, NOUI_KEY_LEFT, NOUI_KEY_UP, NOUI_KEY_DOWN
} NOUI_KEYS;

typedef struct {
	int x;
	int y;
	int width;
	int height;
} Rect;

typedef struct {
	int pressed_key;
	int selected_button_index;
	float delta_time;

	int y_spacing;
	int x_spacing;
} Config;

typedef struct {
	char *items;
	int count;
	int capacity;
} String_Dynamic;


typedef struct {
	Event_Type type;
	int pos[2];
	float gizmo_x_percentage;
	float gizmo_y_percentage;
	int width;
	int height;
	int max_height;
	int gizmo_width;
	int gizmo_height;
	int current_section;
	bool clicked;

	char *displayed_text;

	String_Dynamic str;
	int cursor_x;
	int cursor_offset;
	int border_x;

	int event_index;
} Event;


// default config
Config Global_config = {0,
	.x_spacing = 10,
	.y_spacing = 50
};




#define SECTION_WIDTH 200
int current_section = 0;
int subsection_row_count = 1;
int subsection_num = 0;
#define MAX_EVENTS 256
Event event_array[MAX_EVENTS] = {0};
Event event_array_translated[MAX_EVENTS] = {0};
int event_loop_number = 0;
int event_loop_number_no_window = 0;

void NOUI_init();
Event event_add_text(Event event, char *displayed_text);
#define event_add(event) event_add_text(event, NULL)
Event event_logic();
void event_render();
void event_start(float delta_time);
void update_position();
void event_translate();
void event_update_data();
void event_end();
void event_array_free();
void event_free(int index);
void event_print(Event event);
void event_array_print();

float NOUI_clampf(float val, float min, float max);
void DA_APPEND_STR(String_Dynamic *xs, char *string, int string_length);
void DA_INSERT_STR(String_Dynamic *xs, char *string, int string_length, int index);

bool AABB_detect_point(Rect AABB, int point[2]);

#define ARRAY_INSERT(array, array_length, index, value) do { \
		for (int i = array_length; i > index; --i) { \
			array[i] = array[i-1]; \
		} \
		array[index] = value; \
	} while (0)

#define ARRAY_REMOVE(array, array_length, index) do { \
		for (int i = index; i < array_length - 1; ++i) { \
			array[i] = array[i + 1]; \
		} \
		memset(array + array_length - 1, 0, sizeof(*array)); \
	} while (0)


#define ARRAY_PRINT(array, array_length, format) do { \
		printf(#array " = {"); \
		const int MAX_LINES = 10; \
		bool has_newline = false; \
		for (int i = 0; i < array_length; ++i) { \
			char *separator = ", "; \
			if (i == array_length - 1) { \
				separator = ""; \
			} \
			printf(format "%s", array[i], separator); \
			if ((i + 1) % MAX_LINES == 0) { \
				printf("\n"); \
				has_newline = true; \
				for (int j = 0; j < sizeof(#array) + sizeof(" ="); ++j) { \
					printf(" "); \
				} \
			} \
			if (i == array_length - 1 && has_newline) { \
				printf("\n"); \
				for (int j = 0; j < sizeof(#array) + sizeof(" "); ++j) { \
					printf(" "); \
				} \
			} \
		} \
		printf("}\n"); \
	} while (0)


#define NOUI_IMPLEMENTATION
#ifdef NOUI_IMPLEMENTATION

float NOUI_clampf(float val, float min, float max) {
	if (val < min) val = min;
	else if (val > max) val = max;

	return val;
}
void DA_INSERT_STR(String_Dynamic *xs, char *string, int string_length, int index) {
	if (xs->count > 0 && xs->items[xs->count-1] == '\0') {
		xs->count--;
	}

	for (int i = 0; i < string_length; ++i) {
		if (xs->count >= xs->capacity) {
			if (xs->capacity == 0) xs->capacity = 256;
			else xs->capacity *= 2;

			xs->items = realloc(xs->items, xs->capacity*sizeof(*xs->items));
		}
		xs->count++;
		ARRAY_INSERT(xs->items, xs->count, index, string[i]);
		index++;
	}
}

void DA_APPEND_STR(String_Dynamic *xs, char *string, int string_length) {
	if (xs->count > 0 && xs->items[xs->count-1] == '\0') {
		xs->count--;
	}

	for (int i = 0; i < string_length; ++i) {
		if (xs->count >= xs->capacity) {
			if (xs->capacity == 0) xs->capacity = 256;
			else xs->capacity *= 2;
			xs->items = realloc(xs->items, xs->capacity*sizeof(*xs->items));
			memset(xs->items+xs->count, 0, (xs->capacity - xs->count) * sizeof(char));
		}
		xs->items[xs->count++] = string[i];
	}
}


void event_start(float delta_time) {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		Global_config.selected_button_index = -1;
	}

	Global_config.delta_time = delta_time;
}



void NOUI_init() {
	for (int i = 0; i < MAX_EVENTS; ++i) {
		event_array[i].type = DUMMY;
	}
}


Event event_add_text(Event event, char *displayed_text) {
	event.event_index = event_loop_number;
	event.displayed_text = displayed_text;
	Event *current_event = &event_array[event_loop_number];
	Event *prev_event = &event_array[event_loop_number - 1];

	event.current_section = current_section;
	if (event.type != WINDOW) {
		event.pos[0] += event.current_section * SECTION_WIDTH;
	}
	
	static bool insert_mode = false;
	static bool delete_mode = false;
	bool event_initial = false;
	if (event.type != current_event->type
	    && event.type == TAB) {
		insert_mode = true;
		event = *prev_event;
		event.type = TAB;
	} else if (event.type != current_event->type
	    && current_event->type == TAB) {
		delete_mode = true;
	} else if (event.type != current_event->type) {
		event_initial = true;
	}

	if (insert_mode) {
		//ARRAY_INSERT
		ARRAY_INSERT(event_array, MAX_EVENTS, event_loop_number, event);
		if (event.type == TAB_CLOSE) {
			insert_mode = false;
		}
	} else if (delete_mode) {
		//ARRAY_DELETE
		event_free(event_loop_number);
		int tab_indent = 0;
		tab_indent++;
		ARRAY_REMOVE(event_array, MAX_EVENTS, event_loop_number);
		int tab_indent_copy = 0;
		while (tab_indent != tab_indent_copy) {
			if (current_event->type == TAB) {
				tab_indent++;
			} else if (current_event->type == TAB_CLOSE) {
				tab_indent--;
			}
			ARRAY_REMOVE(event_array, MAX_EVENTS, event_loop_number);
		}
		delete_mode = false;
	} else if (event_initial) {
		event_free(event_loop_number);
		event_array[event_loop_number] = event;
	}

	Event new_event = {0};
	update_position();
	event_translate();
	new_event = event_logic(event);
	if (event.type != WINDOW) {
		event_loop_number_no_window++;
	}
	event_loop_number++;


	return new_event;
}

void event_array_free() {
	for (int i = 0; i < MAX_EVENTS; ++i) {
		event_free(i);
	}
}
void event_free(int index) {
	if (event_array[index].str.items != NULL) {
		free(event_array[index].str.items);
	}
}


void update_position() {
	Event *event_current = &event_array[event_loop_number];
	Event dummy = {0};
	Event *event_prev = &dummy;


	if (event_loop_number > 0) {
		event_prev = &event_array[event_loop_number - 1];
	}

	if (event_current->type == WINDOW) {
		return;
	}
	int y_spacing_copy = Global_config.y_spacing;

	int previous_y = event_prev->pos[1];
	if (event_prev->type == WINDOW) {
		y_spacing_copy = 0;
		previous_y = 0;
	}
	if (event_prev->type == TAB_CLOSE ||
	    event_prev->type == TAB ) {
		Event *event_prev_prev = &event_array[event_loop_number-2];
		previous_y = event_prev_prev->pos[1];
	}


	if (event_current->current_section != event_prev->current_section) {
		previous_y = 0;	
	}


	switch (event_current->type) {
		case TEXT_INPUT:
		case SCROLLBAR:
			event_current->width = SECTION_WIDTH / subsection_row_count;
			break;
		case CHECKBOX:
			event_loop_number_no_window = subsection_row_count;
			break;
		default:
			break;
	}
	

	/*
	int row_num = 1;
	int row_amount = 1;
	int subsection_amount = 1;

	int row_width = subsection_width / row_amount;
	*/
	int subsection_width = 200;

#define MAX_SUBSECTIONS 256
	if (subsection_num > MAX_SUBSECTIONS) {
		return;
	}

	static int subsection_y_array[MAX_SUBSECTIONS];
	if (event_loop_number == 1) {
		memset(subsection_y_array, 0, MAX_SUBSECTIONS * sizeof(int));	
	}

	static int previous_subsection_num = 0;
	event_current->pos[0] = subsection_num * subsection_width;
	if (previous_subsection_num == subsection_num) { 
		event_current->pos[1] = previous_y + y_spacing_copy;
		subsection_y_array[subsection_num] = event_current->pos[1] + y_spacing_copy;
	} else {
		event_current->pos[1] = subsection_y_array[subsection_num];
		previous_subsection_num = subsection_num;
	}
}

Event event_logic() {
	Vector2 pos = GetMousePosition();
	int mouse_pos[] = {(int)pos.x, (int)pos.y};

	Event *event = &event_array[event_loop_number];
	Event *event_translated = &event_array_translated[event_loop_number];

	if (event->type == SCROLLBAR) {
		int gizmo_pos[2] = {event_translated->pos[0] + event_translated->width * event_translated->gizmo_x_percentage,
					event_translated->pos[1] + event_translated->height * event_translated->gizmo_y_percentage};
		Rect gizmo_square = {gizmo_pos[0], gizmo_pos[1], event_translated->gizmo_width, event_translated->gizmo_height};
		bool gizmo_collide = AABB_detect_point(gizmo_square, mouse_pos);

		if (gizmo_collide && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			if (event_translated->gizmo_width == event_translated->width) {
				float percentage_along_scrollbar =
					(float)(mouse_pos[1] - event_translated->pos[1] - event_translated->gizmo_height / 2) / event_translated->height;
				percentage_along_scrollbar = NOUI_clampf(percentage_along_scrollbar, 0.0, 1.0);
				event->gizmo_y_percentage = percentage_along_scrollbar;
			} else if (event_translated->gizmo_height == event_translated->height) {
				// get percentage of mouse to scrollbar
				float percentage_along_scrollbar =
					(float)(mouse_pos[0] - event_translated->pos[0] - event_translated->gizmo_width / 2) / event_translated->width;
				percentage_along_scrollbar = NOUI_clampf(percentage_along_scrollbar, 0.0, 1.0);
				event->gizmo_x_percentage = percentage_along_scrollbar;
			}
		}
	}

	if (event->type == CHECKBOX || event->type == BUTTON) {
		Rect square = {event_translated->pos[0], event_translated->pos[1], event_translated->width, event_translated->height};
		bool collide = AABB_detect_point(square, mouse_pos);

		if (collide && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			event->clicked = !event->clicked;
		}
	}

	if (event->type == TEXT_INPUT) {
		Rect square = {event_translated->pos[0], event_translated->pos[1], event_translated->width, event_translated->height};
		bool collide = AABB_detect_point(square, mouse_pos);

		if (collide && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			Global_config.selected_button_index = event_loop_number;
		}

		if (Global_config.selected_button_index != event_loop_number) {
			event->clicked = false;
		} else {
			event->clicked = true;
		}



		if (event->clicked) {
			char string[2] = {0};
			int key_letter = Global_config.pressed_key;
			string[0] = (char)key_letter;


			if (key_letter == NOUI_KEY_RIGHT) {
				if (event->cursor_x < 0) {
					event->cursor_x++;
				}
			} else if (key_letter == NOUI_KEY_LEFT) {
				if (event->str.count + event->cursor_x > 0) {
					event->cursor_x--;
				}
			} else if (key_letter == NOUI_BACKSPACE) {
				if (event->str.count + event->cursor_x > 0) {
					ARRAY_REMOVE(event->str.items, event->str.count, event->str.count + event->cursor_x - 1);
					event->str.count--;
				}
			} else if (key_letter > 0) {
				if (event->cursor_x == 0) {
					DA_APPEND_STR(&event->str, string, strlen(string));
				} else if (event->cursor_x < 0) {
					char new_string[2] = {0};
					new_string[0] = string[0];
					DA_INSERT_STR(&event->str, new_string, strlen(new_string),
							event->str.count+event->cursor_x);
				}
			}
		}
	}

	Event current_event = *event;
	return current_event;
}



void event_end() {
	event_loop_number = 0;
	event_loop_number_no_window = 0;
}


bool AABB_detect_point(Rect AABB, int point[2]) {
	bool x_collide = false;
	bool y_collide = false;
	x_collide = (point[0] < AABB.x + AABB.width && point[0] > AABB.x);
	y_collide = (point[1] < AABB.y + AABB.height && point[1] > AABB.y);

	return x_collide && y_collide;
}
void event_print(Event event) {
	char *type;
	switch (event.type) {
		case WINDOW:
			type = "Window";
			break;
		case CHECKBOX:
			type = "Checkbox";
			break;
		case BUTTON:
			type = "Button";
			break;
		case RADIOBOX:
			type = "Radiobox";
			break;
		case SCROLLBAR:
			type = "Scrollbar";
			break;
		case TEXT_INPUT:
			type = "Text_Input";
			break;
		case TEXT:
			type = "Text";
			break;
		case DUMMY:
			type = "Dummy";
			break;
		case TAB:
			type = "Tab";
			break;
		case TAB_CLOSE:
			type = "Tab Close";
			break;
		default:
			type = "N/A";
			break;
	}
	if (event.type == DUMMY) {
		return;
	}
	printf("Event_Type = %s\n", type);
}

void event_array_print() {
	int i = 0;
	while (i < event_loop_number) {
		printf("%d: ", i);
		event_print(event_array[i]);
		if (event_array[i].type == DUMMY) {
			return;
		}
		i++;
	}
}
void event_translate() {
	static int translate_x = 0;
	static int translate_y = 0;
	int i = event_loop_number;
	if (event_array[i].type == WINDOW) {
		translate_x = event_array[i].pos[0];
		translate_y = event_array[i].pos[1];
		event_array_translated[i] = event_array[i];
		event_array_translated[i].pos[0] = translate_x;
		event_array_translated[i].pos[1] = translate_y;
	} else {
		event_array_translated[i] = event_array[i];
		event_array_translated[i].pos[0] += translate_x;
		event_array_translated[i].pos[1] += translate_y;
	}
}

void event_render() {
	int i = 0;
	while (i < event_loop_number) {
		Color colour = RED;
		Color gizmo_colour = GREEN;
		Event *event_read = &event_array_translated[i];
		Event *event_write = &event_array[i];
		float font_scale = 1 / 1.5;
		int font_size = event_read->height * font_scale;
		switch (event_read->type) {
			case WINDOW:
				colour = GRAY;
				break;
			case BUTTON:
			case CHECKBOX:
				if (event_read->clicked) {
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

		if (event_read->type == TAB ||
		    event_read->type == TAB_CLOSE) {
			i++;
			continue;
		}


		DrawRectangle(event_read->pos[0],
				event_read->pos[1],
				event_read->width,
				event_read->height,
				colour);


		int text_pos[2];
		int text_width = MeasureText(event_read->displayed_text, font_size);
		text_pos[0] = event_read->pos[0] + event_read->width / 2 - text_width / 2;
		text_pos[1] = event_read->pos[1] + event_read->height / 2 - font_size / 2;

		if (event_read->type == CHECKBOX) {
			DrawText(event_read->displayed_text, event_read->pos[0] + event_read->width + Global_config.x_spacing,
					event_read->pos[1], font_size, BLACK);
		}
		else if (event_read->type == BUTTON) {
			DrawText(event_read->displayed_text, text_pos[0], text_pos[1], font_size, BLACK);
		}
		else if (event_read->type == SCROLLBAR) {
			DrawRectangle(event_read->pos[0] + event_read->width * event_read->gizmo_x_percentage,
					event_read->pos[1] + event_read->height * event_read->gizmo_y_percentage,
					event_read->gizmo_width,
					event_read->gizmo_height,
					gizmo_colour);
			DrawText(event_read->displayed_text, text_pos[0], text_pos[1], font_size, BLACK);
		}
		else if (event_read->type == TEXT_INPUT) {

			int border_width = 8;
			int border_start = event_read->border_x;
			int border_end = border_start + border_width;

			if (event_read->cursor_x + event_read->str.count - 1 < border_start - 2) {
				event_write->border_x--;
			}
			if (event_read->cursor_x + event_read->str.count - 1 > border_end) {
				event_write->border_x++;
			}

			int text_width = MeasureText(event_read->str.items, font_size);


			int text_offset = event_read->width - text_width;
			if (text_offset > 0) {
				text_offset = 0;
			}
			if (border_start > 0) {
				char start_to_border_start[border_start];
				memcpy(start_to_border_start, event_read->str.items, border_start);
				start_to_border_start[border_start-1] = '\0';

				text_offset = -MeasureText(start_to_border_start, font_size);
			}






			// cursor
			int cursor_width = 10;
			int cursor_height = event_read->height;
			Color cursor_colour = DARKGRAY;
			char str[event_read->str.count + event_read->cursor_x + 1];
			memset(str, 0, sizeof(str));
			strncpy(str, event_read->str.items, event_read->str.count + event_read->cursor_x);
			int x = MeasureText(str, font_size);

			// text
			int text_x = event_read->pos[0] + text_offset;
			int cursor_pos = x + text_x;

			int text_pos = event_read->pos[0] + text_offset;

			BeginScissorMode(event_read->pos[0], event_read->pos[1], event_read->width, event_read->height);
			DrawText(event_read->str.items, text_pos, event_read->pos[1], font_size, BLACK);
			EndScissorMode();


			static float cursor_flash = 0;
			cursor_flash += Global_config.delta_time;
			static bool is_flashed = false;
			float flash_time_duration = 1.5;
			if (cursor_flash > flash_time_duration) {
				is_flashed = !is_flashed;
				cursor_flash = 0;
			}
			is_flashed = true;
			if (is_flashed) {
				if (Global_config.selected_button_index == i) {
					DrawRectangle(cursor_pos, event_read->pos[1], cursor_width, cursor_height, cursor_colour);
				}
			}


		}
		i++;

	}
}

#endif
