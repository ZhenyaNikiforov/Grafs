/*- Обход графа в глубину
(задание №1 в домашней работе) -*/

#include <iostream>
#include <vector>  //это для внесения посещённых вершин.
#include <fstream> //-будем читать файл.
using namespace std;

void walkToTheTop(int topNumber, int limit, vector<int> &route, int **matrix) // рекурсивная ф-ция счёта пройденных вершин
{
  route.push_back(topNumber);     // добавляем текущую вершину в список пройденных
  for (int i = 0; i < limit; ++i) // обходим список прикреплённых вершин к текущей вершине
  {
    if (matrix[topNumber][i] == 1) // если в списке прикреплённых какая-то есть, то...
    {
      int s = 0;
      for (s; s < route.size(); ++s) // обходим массив пройденных вершин
      {
        if (i == route[s]) // если индекс прикреплённой есть в массиве посещённых, то...
        {
          break; //...перестаём перебирать массив посещённых, смотрим список прикреплённых дальше
        };
      };
      if (s == route.size()) // если массив посещённых дошёл до конца, то есть индекса этого в нём нет, то...
      {
        walkToTheTop(i, limit, route, matrix); // включаем рекурсию, и дальше смотрим прикреплённые.
      }
    }
  }
  return;
}

int main()
{
  ifstream graphFile;            // объект чтения файла
  graphFile.open("./input.txt"); // открываем файл
  if (!(graphFile.is_open()))    // если не открылся, то...
  {
    graphFile.close();                                       //...закрываем файл, ...
    cout << "Fajl s tablicsej grafa ne otkryilsya!" << endl; //...пишем,...
    return 0;                                                //... и прерываем основную подпрограмму.
  };
  int arrayLength = 0;      // длина массива (в т. ч. внутреннего)
  graphFile >> arrayLength; // читаем из файла длину массивов

  /*-Поскольку длина массивов известна, и задаётся первой же цифрой из файла, я не проверяю окончание файла,
  а заполняю массивы по указанной длине-*/

  int **matrix = new int *[arrayLength]; // матрица смежности это новые указатели в кол-ве arrayLength

  for (int i = 0; i < arrayLength; ++i) // обходим матрицу смежности и...
  {
    matrix[i] = new int[arrayLength]; //...в каждый указатель из этой матрицы помещаем массив int[arrayLength]
  };

  for (int i = 0; i < arrayLength; ++i) // обходим колонки матрицы
  {
    for (int j = 0; j < arrayLength; ++j) // обходим ряд в каждой колонке
    {
      graphFile >> matrix[i][j]; // в ячейки заносим значения из файла
    };
  };

  cout << "Kolichestvo vershin: " << arrayLength << endl; // отображаем количество вершин

  for (int i = 0; i < arrayLength; ++i) // обходим колонки матрицы
  {
    for (int j = 0; j < arrayLength; ++j) // обходим ряд в каждой колонке
    {
      cout << matrix[i][j] << " "; // отображаем символ из ряда
    }
    cout << "\n"; // после каждого ряда сбрасываем строчку
  };

  /*-теперь происходит само исполнение программы-*/

  vector<int> route;                           // делаем пустой массив, куда будем вносить номера пройденных вершин
  walkToTheTop(0, arrayLength, route, matrix); // зовём рекурсивную ф-цию
  cout << "\nObkhod vershin: ";                // перебрасываем строчку, даём объявление:
  for (int i = 0; i < route.size(); ++i)       // пробегаем по массиву вершин...
  {
    cout << route[i] + 1 << " "; // вершины на 1 меньше, поэтому +1
  };
  cout << "\n"; // сбрасываем строчку после выведения

  /*-И вот дальше только чистим память и закрываем файл-источник-*/

  for (int i = 0; i < arrayLength; ++i) // обходим все указатели массива matrix
  {
    delete[] matrix[i]; // удаляем каждый массив под указателем
  };
  delete[] matrix; // удаляем сам массив matrix

  graphFile.close(); // закрываем файл.
  return 0;
}