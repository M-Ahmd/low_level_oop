#include<iostream>

//class Animal {
//public:
//	void wake() { std::cout << "i am animal and i am waking"; }
//};
//class Cat : public Animal {
//	
//};
//
//int main() {
//	Cat cat;
//	cat.wake();
//
//
// }
typedef struct Animal Animal;
void wake(Animal * self) {
	std::cout << "i am animal and i am waking \n";
}


typedef struct Animal {

}Animal;

typedef struct {
	Animal animal;
}Cat;

Animal* createAnimal() {
	Animal* animal = new Animal();
	return animal;
}
Animal* createCat() {
	Cat* cat = new Cat();
	return (Animal*)cat;
}
int main() {
	Animal* normal, * cat;
	cat = createCat();
	normal = createAnimal();
	wake(normal);
	wake((Animal*)cat);

	return 0;
}
