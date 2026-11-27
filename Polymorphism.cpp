//#include<iostream>
//
//
//class Animal {
//public:
//	virtual void MakeSound() { std::cout << "animal are making sound\n"; }
//};
//
//class Cat : public Animal{
//public:
//	void MakeSound()override {
//		std::cout << "cat are making sound\n";
//	}
//};
//class Dog : public Animal
//{
//public:
//	void MakeSound() override {
//		std::cout << "dogs are make sound\n";
//	}
//};
//void makeSound(Animal* animal) {
//	animal->MakeSound();
//}
//int main() {
//	Animal* animal, * cat, * dog;
//	animal = new Animal();
//	cat = new Cat();
//	dog = new Dog();
//
//	makeSound(animal);
//	makeSound(cat);
//	makeSound(dog);
//
//}
#include<iostream>
typedef struct Animal Animal;
typedef struct {
	void (*fun_ptr)(Animal*);
}vtable;

typedef struct Animal {
	vtable *table;
}Animal;
typedef struct Dog {
	Animal animal;
}Dog;
typedef struct Cat {
	Animal animal;
}Cat;

void AnimalSound(Animal* self) {
	std::cout << "i am animal making sound\n";
}
void DogSound(Animal* self) {
	std::cout << "i am Dog making sound\n";
}
void CatSound(Animal* self) {
	std::cout << "i am cat making sound\n";
}
vtable* animal_vtable;
vtable* Cat_vtable;
vtable* Dog_vtable;

Animal* Animal_new() {
	if (animal_vtable == nullptr)
		animal_vtable = (vtable*)malloc(sizeof(vtable));
	animal_vtable->fun_ptr = AnimalSound;
	Animal* animal = (Animal*)malloc(sizeof(Animal) * 1);
	animal->table = animal_vtable;
	return animal;
}
Dog* Dog_new() {
	if(Dog_vtable == nullptr)
		Dog_vtable = (vtable*)malloc(sizeof(vtable));
	Dog_vtable->fun_ptr = DogSound;
	Dog* dog = (Dog*)malloc(sizeof(Dog) * 1);
	dog->animal.table = Dog_vtable;
	return dog;
}
Cat* Cat_new() {
	if (Cat_vtable == nullptr)
		Cat_vtable = (vtable*)malloc(sizeof(vtable));
	Cat_vtable->fun_ptr = CatSound;
	Cat* cat = (Cat*)malloc(sizeof(Cat) * 1);
	cat->animal.table = Cat_vtable;
	return cat;
}
void makeSound(Animal* animal) {
	//animal->table->fun_ptr(animal);
	//compiler do this 
	//1. give me the location of this function_ptr
	vtable* vptr = animal->table;
	//2. go to this location and know the function
	void (*target_func)(Animal*) = vptr->fun_ptr;
	//3 . execute it 
	target_func(animal);
	// cannot make a inline function becuase there is no sure the location
	// and branching problem appear here 
	// 3 move back and force to memory 
}

int main() {
	Animal* animal, * dog, * cat;
	animal =  Animal_new();
	dog = (Animal * )Dog_new();
	cat = (Animal*)Cat_new();

	makeSound(animal);
	makeSound(dog);
	makeSound(cat);
	return 0;
}
