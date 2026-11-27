#ifndef ANIMAL_H
#define ANIMAL_H

// Opaque Pointer: الكومبايلر عارف إن فيه نوع اسمه Animal، بس ميعرفش حجمه ولا جواه إيه
typedef struct Animal Animal;

// Constructor & Destructor (لازم دوال تنشئ وتمسح لأن الكومبايلر ميعرفش حجمه في main)
Animal* Animal_Create(int age);
void Animal_Destroy(Animal* self);

// Getters & Setters (البوابة الوحيدة المسموحة للتعامل مع البيانات)
int Animal_GetAge(const Animal* self);
void Animal_SetAge(Animal* self, int new_age);

#endif
