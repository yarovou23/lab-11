#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <math.h>
#include <time.h>

typedef struct {
	float x;
	float y;
	char name;
} Point;

typedef struct {
	char brand[50];
	char manufacturer[50];
	char type[50];
	int year;
	int reg_day;
	int reg_month;
	int reg_year;
} Car;

void pointPrint(Point z, Point p);
void put_point(Point z);
float dist(Point z, Point w);
Point point_center(Point z, Point w);
int quarter(Point z);
void put_car(Car c);

int main() {
	setlocale(LC_ALL, "RUS");

	Point a, b, m;

	puts("Ââåäèòå íàçâàíèå è êîîðäèíàòû ïåðâîé òî÷êè: ");
	scanf(" %c %f %f", &a.name, &a.x, &a.y);

	puts("Ââåäèòå íàçâàíèå è êîîðäèíàòû âòîðîé òî÷êè:");
	scanf(" %c %f %f", &b.name, &b.x, &b.y);

	pointPrint(a, b);
	printf("×åòâåðòü òî÷êè %c: %d\n", a.name, quarter(a));
	printf("×åòâåðòü òî÷êè %c: %d\n", b.name, quarter(b));

	printf("Ðàññòîÿíèå ìåæäó òî÷êàìè ðàâíî: %.1f\n", dist(a, b));

	m = point_center(a, b);
	printf("Êîîðäèíàòû ñåðåäèíû îòðåçêà: ");
	put_point(m);
	printf("\n\n");

	struct tm* mytime;
	time_t t;
	char msg[100];
	char line[85];
	int day = 0;
	char season[20];

	t = time(NULL);
	mytime = localtime(&t);

	printf("Òåêóùåå âðåìÿ %02d:%02d:%02d\n\n", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

	if (mytime->tm_mon == 11) {
		day = mytime->tm_mday;
		strcpy(season, "çèìû");
	}
	else if (mytime->tm_mon == 0) {
		day = 31 + mytime->tm_mday;
		strcpy(season, "çèìû");
	}
	else if (mytime->tm_mon == 1) {
		day = 62 + mytime->tm_mday;
		strcpy(season, "çèìû");
	}
	else if (mytime->tm_mon == 2) {
		day = mytime->tm_mday;
		strcpy(season, "âåñíû");
	}
	else if (mytime->tm_mon == 3) {
		day = 31 + mytime->tm_mday;
		strcpy(season, "âåñíû");
	}
	else if (mytime->tm_mon == 4) {
		day = 61 + mytime->tm_mday;
		strcpy(season, "âåñíû");
	}
	else if (mytime->tm_mon == 5) {
		day = mytime->tm_mday;
		strcpy(season, "ëåòà");
	}
	else if (mytime->tm_mon == 6) {
		day = 30 + mytime->tm_mday;
		strcpy(season, "ëåòà");
	}
	else if (mytime->tm_mon == 7) {
		day = 61 + mytime->tm_mday;
		strcpy(season, "ëåòà");
	}
	else if (mytime->tm_mon == 8) {
		day = mytime->tm_mday;
		strcpy(season, "îñåíè");
	}
	else if (mytime->tm_mon == 9) {
		day = 30 + mytime->tm_mday;
		strcpy(season, "îñåíè");
	}
	else if (mytime->tm_mon == 10) {
		day = 61 + mytime->tm_mday;
		strcpy(season, "îñåíè");
	}

	sprintf(msg, " èäåò %d äåíü %s ", day, season);

	int len = (int)strlen(msg);
	int left = (80 - len) / 2;
	int right = 80 - len - left;

	for (int row = 0; row < 10; row++) {
		if (row == 0 || row == 9) {
			for (int i = 0; i < 80; i++) line[i] = '*';
			line[80] = '\0';
		}
		else if (row == 4) {
			for (int i = 0; i < left; i++) line[i] = '*';
			sprintf(line + left, "%s", msg);
			for (int i = 0; i < right; i++) line[left + len + i] = '*';
			line[80] = '\0';
		}
		else {
			line[0] = '*';
			for (int i = 1; i < 79; i++) line[i] = ' ';
			line[79] = '*';
			line[80] = '\0';
		}
		printf("%s\n", line);
	}
	printf("\n");

	Car c;
	int current_year = mytime->tm_year + 1900;

	puts("Ââåäèòå ìàðêó àâòîìîáèëÿ:");
	scanf("%49s", c.brand);

	puts("Ââåäèòå ïðîèçâîäèòåëÿ:");
	scanf("%49s", c.manufacturer);

	puts("Ââåäèòå òèï àâòîìîáèëÿ:");
	scanf("%49s", c.type);

	puts("Ââåäèòå ãîä âûïóñêà:");
	scanf("%d", &c.year);

	puts("Ââåäèòå äàòó ðåãèñòðàöèè (äåíü ìåñÿö ãîä ÷åðåç ïðîáåë):");
	scanf("%d %d %d", &c.reg_day, &c.reg_month, &c.reg_year);

	put_car(c);

	if (c.year < 2005 && c.reg_year == current_year) {
		puts("\nÀâòîìîáèëü ïîäõîäèò ïîä óñëîâèå (âûïóùåí äî 2005 ãîäà è çàðåãèñòðèðîâàí â ýòîì ãîäó):");
		put_car(c);
	}
	else {
		puts("\nÀâòîìîáèëü íå ïîäõîäèò ïîä óñëîâèå.");
	}

	return 0;
}

void pointPrint(Point z, Point p) {
	printf("Êîîðäèíàòû òî÷êè %c = (%.1f %.1f)\n", z.name, z.x, z.y);
	printf("Êîîðäèíàòû òî÷êè %c = (%.1f %.1f)\n", p.name, p.x, p.y);
}

void put_point(Point z) {
	printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
	float x, y, res;
	x = pow(z.x - w.x, 2);
	y = pow(z.y - w.y, 2);
	res = sqrt(x + y);
	return res;
}

Point point_center(Point z, Point w) {
	Point m;
	m.name = 'M';
	m.x = (z.x + w.x) / 2.0;
	m.y = (z.y + w.y) / 2.0;
	return m;
}

int quarter(Point z) {
	if (z.x > 0 && z.y > 0) return 1;
	if (z.x < 0 && z.y > 0) return 2;
	if (z.x < 0 && z.y < 0) return 3;
	if (z.x > 0 && z.y < 0) return 4;
	return 0;
}

void put_car(Car c) {
	printf("\nÌàðêà àâòîìîáèëÿ: %s\n", c.brand);
	printf("Ïðîèçâîäèòåëü: %s\n", c.manufacturer);
	printf("Òèï: %s\n", c.type);
	printf("Ãîä âûïóñêà: %d\n", c.year);
	printf("Äàòà ðåãèñòðàöèè: %02d.%02d.%d\n", c.reg_day, c.reg_month, c.reg_year);
}
