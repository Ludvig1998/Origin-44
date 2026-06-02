// Домашнее задание №8(задание №1).cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>

template <class T>
void move_vectors(std::vector<T>& v1, std::vector<T>& v2)
{
	auto it = v1.begin();
	while (it != v1.end())
	{
		v2.push_back(std::move(*it));
		it++;
	}
	auto it2 = v2.begin();
	while (it2 != v2.end())
	{
		std::cout << *it2 << std::endl;
		it2++;
	}
}
int main()
{
	std::vector <std::string> one = { "test_string1", "test_string2" };
	std::vector <std::string> two;
	move_vectors(one, two);
};