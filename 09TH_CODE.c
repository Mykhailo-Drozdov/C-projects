#define _CRT_SECURE_NO_WARNINGS
#include "raylib.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>




int classify(const char* branch_number) {
	if (strcmp(branch_number, "C") == 0) return 1;
	if (strcmp(branch_number, "DEL") == 0) return 2;
	return 3;
}
int main(void) {

	InitWindow(430, 700, "ScreenDesign");
	//чтобы не пересоздавать тоже самое заново и заново и не тратить место зря

	const char* text_in_buttons[20] = {

		 "C","DEL","%", "/",
		 "7", "8", "9", "*",
		 "4", "5", "6", "-",
		 "1", "2", "3", "+",
		 "()","0", ".", "="
	};

	char what_user_pressed[100] = ""; //чтобы не стиралось
	char lines_generating_value_holder[10] = ""; //когда строка доходит до предела то этот счетчи записиваает какой это индекс чтобы отделить 
	int lenght_of_upper_rectangle_that_calculates = 410; //работает в цикле if 1 раз на 1 кадр а потом стираеться
	int x_axis_for_showing_what_was_typed;
	int index_to_cut_it;
	int counter_;
	char tokens_holder_in_between[100] = "";
	int counter_for_the_tokens2 = 0;
	int counter_for_the_tokens3 = 0;

	//размер шрифта 40 270(это 260 + 10)-40=220 и +5 так как 

	while (!WindowShouldClose()) {

		int i = 1;
		int x_axis = 10;
		int y_axis = 290;
		int counter = 0;
		int counter_with_no_limit = 0;
		int y_axis_for_showing_what_was_typed = 230;
		int font_size_40 = 40;
		char last = '\0'; //char last; не вариант так как там мусор будет и если допишу строки где буду использивать, то будет не работать и вариант написать char last = ""; не канает так как там будут 2 символа \0 вместо одного что для char существенно
		// КАВИЧКИ ГОВОРЯТ ЕСЛИ ОДИНАРНИЕ ТО 1 СИМВОЛ ЕСЛИ 2НИЕ ,ТО СТРОКА И ЕСЛИ НАПИСАТЬ '' вместо "" ТО ОШИБКА ВИЙДЕТ ТАК КАК '' не существует на Си
		char sign = 0;
		int lines_separater = 0;
		int openings_bracket_index = 0;
		int closings_bracket_index = 0;
		int loop_escaper = 0;


		double calculated_result = 0;
		double number1 = 0;
		double number2 = 0;
		char holder_for_calculated_result_before_inserting_it[100];
		int has_sign = 0;

		int v = 0;






		BeginDrawing();
		ClearBackground(BLACK);

		DrawRectangle(5, 5, 420, 690, SKYBLUE);
		DrawRectangle(10, 10, 410, 260, DARKGRAY);


		for (i; i < 5; i++) {
			DrawRectangle(x_axis, y_axis, 95, 72, DARKGRAY); //1ST BUTTON 


			int button_text_placement = ((95 - MeasureText(text_in_buttons[counter], font_size_40)) / 2);
			DrawText(text_in_buttons[counter], x_axis + button_text_placement, y_axis + 16, font_size_40, GOLD);
			Rectangle current_button_limitations = { (float)x_axis , (float)y_axis , 95.0f ,72.0f }; //Структура Rectangle ожидает дробные числа (float)
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), current_button_limitations)) {

				switch (classify(text_in_buttons[counter])) {
				case 1:what_user_pressed[0] = '\0'; break;
				case 2:
					if (strlen(what_user_pressed) > 0) {
						what_user_pressed[strlen(what_user_pressed) - 1] = '\0';
						break;
					}
				case 3:
					if ((strlen(what_user_pressed) > 0) && (strcmp(text_in_buttons[counter], "()") == 0)) {
						last = what_user_pressed[strlen(what_user_pressed) - 1];
						if (last == '.') { // ПОСЛЕ ТОЧКИ НЕЛЬЗЯ СТАВИТЬ СКОБКИ
						}
						else if ((last == '+') || (last == '-') || (last == '*') || (last == '/') || (last == '%')) {
							strcat(what_user_pressed, "(");
						}
						else {
							strcat(what_user_pressed, ")");
						}
					}
					else {
						if (strcmp(text_in_buttons[counter], "=") == 0) {

						}
						strcat(what_user_pressed, text_in_buttons[counter]); //буфер без = "", = случайный мусор из памяти,= нету компиляции
						last = what_user_pressed[strlen(what_user_pressed) - 1]; //ЧТОБЫ ПОЛУЧАЛА ЗНАЧЕНИЯ НЕ ЛИШЬ ПРИ НАЖАТИИ () А ВО ВСЕХ СЛУЧИЯХ 
						counter_with_no_limit++;
						break;
					}
				}

			}



			x_axis = x_axis + 95 + 10;
			if (i == 4) { // transition to the next row
				i = 0; // at } it will make i++ so 0 + 1 = 1 same as at the beginning
				x_axis = 10;
				y_axis = y_axis + 72 + 10;
			} //56
			counter++;
			if (counter == 20) {
				i = 4;
			} //62
		} //40 for cycle

		if (last != '=') {
			if (MeasureText(what_user_pressed, font_size_40) <= 380) {
				x_axis_for_showing_what_was_typed = lenght_of_upper_rectangle_that_calculates - MeasureText(what_user_pressed, font_size_40);
				DrawText(TextSubtext(what_user_pressed, 0, strlen(what_user_pressed)), x_axis_for_showing_what_was_typed, y_axis_for_showing_what_was_typed - (40 * lines_separater), font_size_40, GOLD);
			}

			else if (MeasureText(what_user_pressed, font_size_40) >= 380) {
				int changing_lenght_of_what_user_typed = strlen(what_user_pressed);
				int p;
				int safety_counter = 0;
				while (changing_lenght_of_what_user_typed > 0) {
					p = changing_lenght_of_what_user_typed;
					safety_counter++;
					if (safety_counter == 100) {
						printf("67 ");
						break;
					}
					if (MeasureText(TextSubtext(what_user_pressed, 0, changing_lenght_of_what_user_typed), font_size_40) >= 380) {
						for (p; p >= 0; p--) {
							if (MeasureText(TextSubtext(what_user_pressed, p, changing_lenght_of_what_user_typed - p), font_size_40) >= 380) {
								x_axis_for_showing_what_was_typed = lenght_of_upper_rectangle_that_calculates - MeasureText(TextSubtext(what_user_pressed, p, changing_lenght_of_what_user_typed - p), font_size_40);

								DrawText(TextSubtext(what_user_pressed, p, changing_lenght_of_what_user_typed - p), x_axis_for_showing_what_was_typed, y_axis_for_showing_what_was_typed - (40 * lines_separater), font_size_40, GOLD);
								changing_lenght_of_what_user_typed = p;
								lines_separater++;
								break;


							}
						}
					}
					else {
						if (lines_separater >= 6) {
							what_user_pressed[strlen(what_user_pressed) - 1] = '\0';
							break;
						}
						else {
							x_axis_for_showing_what_was_typed = lenght_of_upper_rectangle_that_calculates - MeasureText(TextSubtext(what_user_pressed, 0, changing_lenght_of_what_user_typed), font_size_40);
							DrawText(TextSubtext(what_user_pressed, 0, changing_lenght_of_what_user_typed), x_axis_for_showing_what_was_typed, y_axis_for_showing_what_was_typed - (40 * lines_separater), font_size_40, GOLD);
							changing_lenght_of_what_user_typed = 0;
							break;
						}
					}

				}
			}
		}

		else if (last == '=') {
			strcpy(tokens_holder_in_between, what_user_pressed);
			tokens_holder_in_between[strlen(tokens_holder_in_between) - 1] = '\0'; // убираем "=" в конце

			while (1) {
				int multiplication_or_division_index = 0;
				int multiplication_or_division_symbol = 0;
				int slice_begin_before_multiplication_or_division_symbol = 0;
				int slice_end_before_multiplication_or_division_symbol = 0;
				int slice_begin_after_multiplication_or_division_symbol = 0;
				int slice_end_after_multiplication_or_division_symbol = 0;

				int addition_or_subtraction_index = 0;
				int addition_or_subtraction_symbol = 0;
				int slice_begin_before_addition_or_subtraction_symbol = 0;
				int slice_end_before_addition_or_subtraction_symbol = 0;
				int slice_begin_after_addition_or_subtraction_symbol = 0;
				int slice_end_after_addition_or_subtraction_symbol = 0;

				loop_escaper = 0; //если найду пару то станет 1 значит надо скидивать счетчик для поддсчета других пар, ведь уже после 1ой будет 1 и не меняеться потом значение
				has_sign = 0;
				for (int d = 0; d < (strlen(tokens_holder_in_between)); d++) {
					if (tokens_holder_in_between[d] == '(') {
						openings_bracket_index = d;
					}
					if (tokens_holder_in_between[d] == ')') {
						has_sign = 1;
						closings_bracket_index = d;
						loop_escaper = 1;
						break;
						//тут короче смотрю есть ли там * или / и если да тоже записиваю индекса с ЧИСЛА , НЕ ЦИФРИ делаю из низ обичное число пока не остануться лишь + - и там я в конце получу лишь 1 число что обратно в строку вставлю
					}
				}
				if (loop_escaper == 1) {
					for (int o = openings_bracket_index + 1; o < closings_bracket_index; o++) {
						if ((tokens_holder_in_between[o] == '+') || (tokens_holder_in_between[o] == '-') || (tokens_holder_in_between[o] == '*') || (tokens_holder_in_between[o] == '/') || (tokens_holder_in_between[o] == '%')) {
							has_sign = 2;
						}
					}
					if (has_sign != 2) {
						memmove(&tokens_holder_in_between[closings_bracket_index], &tokens_holder_in_between[closings_bracket_index + 1], strlen(tokens_holder_in_between) - closings_bracket_index);
						memmove(&tokens_holder_in_between[openings_bracket_index], &tokens_holder_in_between[openings_bracket_index + 1], strlen(tokens_holder_in_between) - openings_bracket_index);
						continue;
					}

				}
				if (loop_escaper == 0) { //позволяет покинуть цикл если скобок ненашлось
					openings_bracket_index = 0;
					closings_bracket_index = strlen(tokens_holder_in_between);
				}
				sign = 0;
				for (int z = 0; z < closings_bracket_index; z++) {
					if ((tokens_holder_in_between[z] == '+') || (tokens_holder_in_between[z] == '-') || (tokens_holder_in_between[z] == '*') || (tokens_holder_in_between[z] == '/') || (tokens_holder_in_between[z] == '%')) {

						sign = tokens_holder_in_between[z];
						break;
					}
				}
				if (sign == 0) {
					calculated_result = atof(TextSubtext(tokens_holder_in_between, 0, closings_bracket_index));
					break;
				}
				loop_escaper = 1;




				int q = openings_bracket_index;
				for (q; q < closings_bracket_index; q++) {
					sign = tokens_holder_in_between[q];
					if ((sign == '*') || (sign == '/')) {
						loop_escaper = 2;
					}
					if (loop_escaper == 2) {
						multiplication_or_division_index = q; //where
						multiplication_or_division_symbol = tokens_holder_in_between[q]; //value

						if (multiplication_or_division_index != 0) {
							for (int w = multiplication_or_division_index; w < closings_bracket_index; w++) {
								sign = tokens_holder_in_between[w];
								if ((slice_begin_after_multiplication_or_division_symbol == 0) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
									slice_begin_after_multiplication_or_division_symbol = w;
								}
								if (((w + 1 == closings_bracket_index) || (tokens_holder_in_between[w + 1] == '+') || (tokens_holder_in_between[w + 1] == '-') || (tokens_holder_in_between[w + 1] == '*') || (tokens_holder_in_between[w + 1] == '/') || (tokens_holder_in_between[w + 1] == '%')) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
									slice_end_after_multiplication_or_division_symbol = w;
									break;
								}
							}
							for (int l = multiplication_or_division_index; l > openings_bracket_index; l--) {
								sign = tokens_holder_in_between[l];
								if ((slice_end_before_multiplication_or_division_symbol == 0) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
									slice_end_before_multiplication_or_division_symbol = l;
								}
								if (((tokens_holder_in_between[l - 1] == '+') || (tokens_holder_in_between[l - 1] == '-') || (tokens_holder_in_between[l - 1] == '*') || (tokens_holder_in_between[l - 1] == '/') || (tokens_holder_in_between[l - 1] == '%') || (tokens_holder_in_between[l - 1] == '(')) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%') && (sign != '(')) {
									slice_begin_before_multiplication_or_division_symbol = l;
									break;
								}
								
							}
							number1 = atof(TextSubtext(tokens_holder_in_between, slice_begin_before_multiplication_or_division_symbol, slice_end_before_multiplication_or_division_symbol + 1 - slice_begin_before_multiplication_or_division_symbol)); //при (23*5) скажем 2 по индексу 1 начало а 3 по индексу 2 конец 2-1 = 1  
							number2 = atof(TextSubtext(tokens_holder_in_between, slice_begin_after_multiplication_or_division_symbol, slice_end_after_multiplication_or_division_symbol + 1 - slice_begin_after_multiplication_or_division_symbol));//при ТекстСабатекст от 1ого диджита длина 1 и у нас вийдет лишь 2 вместо 23 поэтому добавляем + 1
							if (multiplication_or_division_symbol == '*') {
								calculated_result = number1 * number2;
							}
							else if (multiplication_or_division_symbol == '/') {
								if (number2 != 0) {
									calculated_result = number1 / number2;
								}
								else {
									printf("you can not divide by zero");
								}
							}
							snprintf(holder_for_calculated_result_before_inserting_it, sizeof(holder_for_calculated_result_before_inserting_it), "%g", calculated_result); // КУДА , СКОЛЬКО МАКСИМУМ ЗАПИСАТЬ , КАКОЙ ТИП ДАННЫХ ОЖИДАТЬ И ПО КАКОЙ ИНСТРУКЦИИ ПРЕВРАЩЯТЬ(К ПРИМЕРУ УБРАТЬ НУЛИ), ОТКУДА БРАТЬ ДАННЫЕ
							memmove(&tokens_holder_in_between[slice_begin_before_multiplication_or_division_symbol] + strlen(holder_for_calculated_result_before_inserting_it), &tokens_holder_in_between[slice_end_after_multiplication_or_division_symbol + 1], strlen(tokens_holder_in_between) - slice_end_after_multiplication_or_division_symbol); // тут +1 изза \0 чтобы была граница которое отделяет от мусора после нее ведь старие данные я не стераю
							memcpy(&tokens_holder_in_between[slice_begin_before_multiplication_or_division_symbol], holder_for_calculated_result_before_inserting_it, strlen(holder_for_calculated_result_before_inserting_it));//КУДА, ОТКУДА, СКОЛЬКО
							break;
						}
					}

				}


				if (loop_escaper == 1) {
					loop_escaper = 0;
					v = openings_bracket_index;
					for (v; v < closings_bracket_index; v++) {
						sign = tokens_holder_in_between[v];
						if ((sign == '+') || (sign == '-')) {
							addition_or_subtraction_index = v; //where
							addition_or_subtraction_symbol = tokens_holder_in_between[v]; //value

							if (addition_or_subtraction_index != 0) {
								for (int m = addition_or_subtraction_index; m < closings_bracket_index; m++) {
									sign = tokens_holder_in_between[m];
									if ((slice_begin_after_addition_or_subtraction_symbol == 0) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
										slice_begin_after_addition_or_subtraction_symbol = m;
									}
									if (((m + 1 == closings_bracket_index) || (tokens_holder_in_between[m + 1] == '+') || (tokens_holder_in_between[m + 1] == '-') || (tokens_holder_in_between[m + 1] == '*') || (tokens_holder_in_between[m + 1] == '/')) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
										slice_end_after_addition_or_subtraction_symbol = m;
										break;
									}
								}
								for (int t = addition_or_subtraction_index; t > openings_bracket_index; t--) {
									sign = tokens_holder_in_between[t];
									if ((slice_end_before_addition_or_subtraction_symbol == 0) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%')) {
										slice_end_before_addition_or_subtraction_symbol = t;
									}
									if (((tokens_holder_in_between[t - 1] == '+') || (tokens_holder_in_between[t - 1] == '-') || (tokens_holder_in_between[t - 1] == '*') || (tokens_holder_in_between[t - 1] == '/') || (tokens_holder_in_between[t - 1] == '%') || (tokens_holder_in_between[t - 1] == '(')) && (sign != '+') && (sign != '-') && (sign != '*') && (sign != '/') && (sign != '%') && (sign != '(')) {
										slice_begin_before_addition_or_subtraction_symbol = t;
										break;
									}

								}
								number1 = atof(TextSubtext(tokens_holder_in_between, slice_begin_before_addition_or_subtraction_symbol, slice_end_before_addition_or_subtraction_symbol + 1 - slice_begin_before_addition_or_subtraction_symbol)); //при (23*5) скажем 2 по индексу 1 начало а 3 по индексу 2 конец 2-1 = 1  
								number2 = atof(TextSubtext(tokens_holder_in_between, slice_begin_after_addition_or_subtraction_symbol, slice_end_after_addition_or_subtraction_symbol + 1 - slice_begin_after_addition_or_subtraction_symbol));//при ТекстСабатекст от 1ого диджита длина 1 и у нас вийдет лишь 2 вместо 23 поэтому добавляем + 1
								if (addition_or_subtraction_symbol == '+') {

									calculated_result = number1 + number2;
								}
								else if (addition_or_subtraction_symbol == '-') {

									calculated_result = number1 - number2;

								}

								snprintf(holder_for_calculated_result_before_inserting_it, sizeof(holder_for_calculated_result_before_inserting_it), "%g", calculated_result); // КУДА , СКОЛЬКО МАКСИМУМ ЗАПИСАТЬ , КАКОЙ ТИП ДАННЫХ ОЖИДАТЬ И ПО КАКОЙ ИНСТРУКЦИИ ПРЕВРАЩЯТЬ(К ПРИМЕРУ УБРАТЬ НУЛИ), ОТКУДА БРАТЬ ДАННЫЕ
								memmove(&tokens_holder_in_between[slice_begin_before_addition_or_subtraction_symbol] + strlen(holder_for_calculated_result_before_inserting_it), &tokens_holder_in_between[slice_end_after_addition_or_subtraction_symbol + 1], strlen(tokens_holder_in_between) - slice_end_after_addition_or_subtraction_symbol);
								closings_bracket_index = openings_bracket_index + strlen(holder_for_calculated_result_before_inserting_it) + 1; //Я НАХОЖК МЕСТО ГДЕ ПОСЛЕДНИЙ СИМВОЛ ЧИСЛА А ) СКОБКА ЭТО ЭТО МЕСТО + 1
								memcpy(&tokens_holder_in_between[slice_begin_before_addition_or_subtraction_symbol], holder_for_calculated_result_before_inserting_it, strlen(holder_for_calculated_result_before_inserting_it));//КУДА, ОТКУДА, СКОЛЬКО
								break;
							}

						}
					}

				}
			}
			strcpy(what_user_pressed, tokens_holder_in_between);
			x_axis_for_showing_what_was_typed = lenght_of_upper_rectangle_that_calculates - MeasureText(what_user_pressed, font_size_40);
			DrawText(TextSubtext(what_user_pressed, 0, strlen(what_user_pressed)), x_axis_for_showing_what_was_typed, 290, font_size_40, GOLD);
		}


		EndDrawing();


	} //10 если закрою то закроеться окно и перейду в терминал так что НЕ ЗАКРИАТЬ И ПОСЛЕ НИЧЕГО НЕ ПИСАТЬ
} //7
