//#include<iostream>
//
//class Animal {
//public:
//	virtual void MakeSound() = 0;
//};
//
//class Cat : public Animal {
//public:
//	void MakeSound()override {
//		std::cout << "i am cat \n";
//	}
//};
//
//class Dog : public Animal {
//public:
//	void MakeSound()override {
//		std::cout << "i am dog \n";
//	}
//};
//int main() {
//	Animal* cat, * dog;
//	dog = new Dog();
//	cat = new Cat();
//
//	dog->MakeSound();
//	cat->MakeSound();
//}

#include<iostream>
#include <cstdlib>
using namespace std;


typedef struct vtable {
	void (*MakeSound)(struct Animal*);
}vtable;

typedef struct Animal {
	vtable* table;
}Animal;

void PureVirtualCalled(Animal* self) {
	std::cerr << "Error: Pure virtual function called!\n";
	std::exit(1);
}
vtable animal_abstract_table = { PureVirtualCalled };

typedef struct Cat {
	Animal animal;
}Cat;
typedef struct Dog {
	Animal animal;
}Dog;

vtable* cattable = nullptr;
vtable* dogtable = nullptr;

Animal* CreateAnimal() {
	return nullptr;
}

void CatSound(Animal * animal) {
	std::cout << "I am a cat\n";
}
Cat* CreateCat() {
	if (cattable == nullptr) {
		cattable = new vtable();
		cattable->MakeSound = CatSound;
	}
	Cat* cat = new Cat();
	cat->animal.table = cattable;
	return cat;
}
void DogSound(Animal* animal) {
	std::cout << "I am a dog\n";
}
Dog* CreateDog() {
	if (dogtable == nullptr) {
		dogtable = new vtable();
		dogtable->MakeSound = DogSound;
	}
	Dog* dog = new Dog();
	dog->animal.table = dogtable;
	return dog;
}

void MakeSound(Animal* animal) {
	animal->table->MakeSound(animal);
}
int main() {
	Animal *animal,* dog, * cat;
	animal = CreateAnimal();
	dog = (Animal*)CreateDog();
	cat = (Animal*)CreateCat();

	MakeSound(dog);
	MakeSound(cat);
}
