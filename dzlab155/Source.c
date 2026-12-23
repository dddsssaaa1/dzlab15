#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_LEN 256

int is_separator(char c) {
	return c == ' ' || (c > 0 && c < 128 && ispunct((unsigned char)c));
}

int count_words_a(const char* str) {
	int count = 0;
	for (int i = 0; str[i] != '\0'; i++) {
		int word_start = (i == 0 || is_separator(str[i - 1]));
		char c = str[i];
		if (word_start && (c == 'a' || c == 'A' || c == (char)0xE0 || c == (char)0xC0)) {
			count++;
		}
	}
	return count;
}
int main(void) {
	char str[MAX_LEN];
	int count;

#ifdef _WIN32
	system("chcp 1251 > nul");
#endif
	setlocale(LC_CTYPE, ".UTF8");

	printf("Введите строку: ");
	if (fgets(str, MAX_LEN, stdin) == NULL) {
		printf("Ошибка ввода строки.\n");
		return 1;
	}
	str[strcspn(str, "\r\n")] = '\0';

	if (str[0] == '\0') {
		printf("Введена пустая строка.\n");
		return 0;
	}
	count = count_words_a(str);
	printf("Слов, начинающихся на букву «а»: %d\n", count);

	return 0;
}