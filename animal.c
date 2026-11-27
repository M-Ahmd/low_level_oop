#include "animal.h"
#include <stdlib.h>
#include <stdio.h>

// التعريف الكامل مخفي هنا جوه ملف .c فقط
struct Animal {
    int age;
};

Animal* Animal_Create(int age) {
    Animal* a = (Animal*)malloc(sizeof(Animal));
    if (a != NULL) {
        a->age = (age >= 0) ? age : 0; // حماية البيانات من القيم السالبة
    }
    return a;
}

void Animal_Destroy(Animal* self) {
    free(self);
}

int Animal_GetAge(const Animal* self) {
    return self->age;
}

void Animal_SetAge(Animal* self, int new_age) {
    if (new_age >= 0) {
        self->age = new_age;
    } else {
        printf("Error: Age cannot be negative!\n");
    }
}
