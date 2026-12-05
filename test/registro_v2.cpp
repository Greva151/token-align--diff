// Registro dei voti: versione 2 (media decimale, controllo duplicati)
#include <iostream>
#include <cstring>

const int MAX_STUDENTS = 100;
const int MAX_GRADES = 10;
const int NAME_LENGTH = 32;
const int PASS_GRADE = 18;

struct Student {
  char name[NAME_LENGTH];
  int id;
  int grades[MAX_GRADES];
  int gradeCount;
};

struct Registry {
  Student *students;
  int count;
  int capacity;
};

/* crea un registro vuoto con la capacità richiesta */
Registry *createRegistry(int capacity) {
  Registry *registry = new Registry;
  registry->students = new Student[capacity];
  registry->count = 0;
  registry->capacity = capacity;
  return registry;
}

void deleteRegistry(Registry *registry) {
  delete[] registry->students;
  delete registry;
}

/* copia il nome carattere per carattere */
void copyName(char *dest, const char *src) {
  int i = 0;
  while (src[i] != '\0' && i < NAME_LENGTH - 1) {
    dest[i] = src[i];
    i++;
  }
  dest[i] = '\0';
}

Student *findStudent(Registry *registry, int id) {
  for (int i = 0; i < registry->count; ++i) {
    if (registry->students[i].id == id)
      return &registry->students[i];
  }
  return nullptr;
}

bool addStudent(Registry *registry, const char *name, int id) {
  if (registry->count >= registry->capacity)
    return false;

  /* nuovo: due studenti non possono avere la stessa matricola */
  if (findStudent(registry, id) != nullptr) {
    std::cerr << "Matricola gia' presente: " << id << std::endl;
    return false;
  }

  Student *s = &registry->students[registry->count];
  copyName(s->name, name);
  s->id = id;
  s->gradeCount = 0;
  registry->count++;
  return true;
}

bool addGrade(Student *student, int grade) {
  if (student->gradeCount >= MAX_GRADES)
    return false;
  if (grade < 0 || grade > 30)
    return false;

  student->grades[student->gradeCount] = grade;
  student->gradeCount++;
  return true;
}

int sumGrades(const Student *student) {
  int sum = 0;
  for (int i = 0; i < student->gradeCount; ++i)
    sum += student->grades[i];
  return sum;
}

double average(const Student *student) {
  if (student->gradeCount == 0)
    return 0;
  return (double)sumGrades(student) / student->gradeCount;
}

int maxGrade(const Student *student) {
  int highest = 0;
  for (int i = 0; i < student->gradeCount; ++i) {
    if (student->grades[i] > highest)
      highest = student->grades[i];
  }
  return highest;
}

int countPassed(const Student *student) {
  int passed = 0;
  for (int i = 0; i < student->gradeCount; ++i) {
    if (student->grades[i] >= PASS_GRADE)
      passed++;
  }
  return passed;
}

/* vero se lo studente ha almeno un voto insufficiente */
bool hasFailed(const Student *student) {
  for (int i = 0; i < student->gradeCount; ++i) {
    if (student->grades[i] < PASS_GRADE)
      return true;
  }
  return false;
}

/* scambia due studenti */
void swapStudents(Student *a, Student *b) {
  Student tmp = *a;
  *a = *b;
  *b = tmp;
}

/* ordina per media con bubble sort, dalla più alta alla più bassa */
void sortByAverage(Registry *registry) {
  for (int i = 0; i < registry->count - 1; ++i) {
    bool swapped = false;
    for (int j = 0; j < registry->count - 1 - i; ++j) {
      if (average(&registry->students[j]) <
          average(&registry->students[j + 1])) {
        swapStudents(&registry->students[j], &registry->students[j + 1]);
        swapped = true;
      }
    }
    if (!swapped)
      break;
  }
}

void printStudent(const Student *student)
{
    std::cout << student->id << " " << student->name << ": ";
    for (int i = 0; i < student->gradeCount; ++i)
        std::cout << student->grades[i] << " ";
    std::cout << "media " << average(student) << std::endl;
}

void printRegistry(const Registry *registry) {
  std::cout << "Registro (" << registry->count << " studenti)" << std::endl;
  for (int i = 0; i < registry->count; ++i)
    printStudent(&registry->students[i]);
}

/* stampa solo gli studenti con media sufficiente */
void printPassing(const Registry *registry) {
  for (int i = 0; i < registry->count; ++i) {
    if (average(&registry->students[i]) >= PASS_GRADE)
      printStudent(&registry->students[i]);
  }
}

char gradeLetter(int grade) {
  if (grade >= 27)
    return 'A';
  if (grade >= 24)
    return 'B';
  if (grade >= 21)
    return 'C';
  if (grade >= 18)
    return 'D';
  return 'E';
}

void printLetters(const Student *student) {
  for (int i = 0; i < student->gradeCount; ++i)
    std::cout << gradeLetter(student->grades[i]);
  std::cout << std::endl;
}

int countAbove(const Registry *registry, double threshold) {
  int total = 0;
  for (int i = 0; i < registry->count; ++i) {
    if (average(&registry->students[i]) > threshold)
      total++;
  }
  return total;
}

bool removeStudent(Registry *registry, int id) {
  for (int i = 0; i < registry->count; ++i) {
    if (registry->students[i].id == id) {
      for (int j = i; j < registry->count - 1; ++j)
        registry->students[j] = registry->students[j + 1];
      registry->count -= 1;
      return true;
    }
  }
  return false;
}

int main() {
  Registry *registry = createRegistry(MAX_STUDENTS);

  addStudent(registry, "Rossi", 101);
  addStudent(registry, "Bianchi", 102);
  addStudent(registry, "Verdi", 103);
  addStudent(registry, "Neri", 104);
  addStudent(registry, "Gialli", 105);
  addStudent(registry, "Doppione", 101);

  Student *s = findStudent(registry, 101);
  if (s != nullptr) {
    addGrade(s, 28);
    addGrade(s, 30);
    addGrade(s, 26);
  }

  s = findStudent(registry, 102);
  if (s != nullptr) {
    addGrade(s, 18);
    addGrade(s, 21);
  }

  s = findStudent(registry, 103);
  if (s != nullptr) {
    addGrade(s, 15);
    addGrade(s, 19);
    addGrade(s, 22);
  }

  s = findStudent(registry, 104);
  if (s != nullptr)
    addGrade(s, 27);

  s = findStudent(registry, 105);
  if (s != nullptr) {
    addGrade(s, 30);
    addGrade(s, 29);
  }

  printRegistry(registry);

  sortByAverage(registry);
  std::cout << "Ordinati per media:" << std::endl;
  printRegistry(registry);

  std::cout << "Studenti promossi:" << std::endl;
  printPassing(registry);

  std::cout << "Sopra il 24: " << countAbove(registry, 24.0) << std::endl;

  removeStudent(registry, 103);
  printRegistry(registry);

  deleteRegistry(registry);
  return 0;
}
