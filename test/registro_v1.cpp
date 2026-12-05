// Registro dei voti: versione 1
#include <iostream>
#include <cstring>

const int MAX_STUDENTS = 50;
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

/* crea un registro vuoto */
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

bool addStudent(Registry *registry, const char *name, int id) {
  if (registry->count >= registry->capacity)
    return false;

  Student *s = &registry->students[registry->count];
  copyName(s->name, name);
  s->id = id;
  s->gradeCount = 0;
  registry->count++;
  return true;
}

Student *findStudent(Registry *registry, int id) {
  for (int i = 0; i < registry->count; i++) {
    if (registry->students[i].id == id)
      return &registry->students[i];
  }
  return nullptr;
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
  for (int i = 0; i < student->gradeCount; i++)
    sum = sum + student->grades[i];
  return sum;
}

int average(const Student *student) {
  if (student->gradeCount == 0)
    return 0;
  return sumGrades(student) / student->gradeCount;
}

int maxGrade(const Student *student) {
  int best = 0;
  for (int i = 0; i < student->gradeCount; i++) {
    if (student->grades[i] > best)
      best = student->grades[i];
  }
  return best;
}

int minGrade(const Student *student) {
  int worst = 30;
  for (int i = 0; i < student->gradeCount; i++) {
    if (student->grades[i] < worst)
      worst = student->grades[i];
  }
  return worst;
}

int countPassed(const Student *student) {
  int passed = 0;
  for (int i = 0; i < student->gradeCount; i++) {
    if (student->grades[i] >= PASS_GRADE)
      passed++;
  }
  return passed;
}

/* scambia due studenti */
void swapStudents(Student *a, Student *b) {
  Student tmp = *a;
  *a = *b;
  *b = tmp;
}

/* ordina per media con bubble sort */
void sortByAverage(Registry *registry) {
  for (int i = 0; i < registry->count - 1; i++) {
    for (int j = 0; j < registry->count - 1 - i; j++) {
      if (average(&registry->students[j]) <
          average(&registry->students[j + 1]))
        swapStudents(&registry->students[j], &registry->students[j + 1]);
    }
  }
}

void printStudent(const Student *student) {
  std::cout << student->id << " " << student->name << ": ";
  for (int i = 0; i < student->gradeCount; i++)
    std::cout << student->grades[i] << " ";
  std::cout << "media " << average(student) << std::endl;
}

void printRegistry(const Registry *registry) {
  std::cout << "Registro (" << registry->count << " studenti)" << std::endl;
  for (int i = 0; i < registry->count; i++)
    printStudent(&registry->students[i]);
}

/* stampa solo gli studenti con media sufficiente */
void printPassing(const Registry *registry) {
  for (int i = 0; i < registry->count; i++) {
    if (average(&registry->students[i]) >= PASS_GRADE)
      printStudent(&registry->students[i]);
  }
}

char gradeLetter(int grade) {
  if (grade >= 28)
    return 'A';
  if (grade >= 25)
    return 'B';
  if (grade >= 22)
    return 'C';
  if (grade >= 18)
    return 'D';
  return 'F';
}

void printLetters(const Student *student) {
  for (int i = 0; i < student->gradeCount; i++)
    std::cout << gradeLetter(student->grades[i]);
  std::cout << std::endl;
}

int countAbove(const Registry *registry, int threshold) {
  int total = 0;
  for (int i = 0; i < registry->count; i++) {
    if (average(&registry->students[i]) > threshold)
      total++;
  }
  return total;
}

bool removeStudent(Registry *registry, int id) {
  for (int i = 0; i < registry->count; i++) {
    if (registry->students[i].id == id) {
      for (int j = i; j < registry->count - 1; j++)
        registry->students[j] = registry->students[j + 1];
      registry->count--;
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

  Student *s = findStudent(registry, 101);
  if (s != nullptr) {
    addGrade(s, 28);
    addGrade(s, 30);
    addGrade(s, 25);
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

  printRegistry(registry);

  sortByAverage(registry);
  std::cout << "Ordinati per media:" << std::endl;
  printRegistry(registry);

  std::cout << "Promossi:" << std::endl;
  printPassing(registry);

  std::cout << "Sopra il 24: " << countAbove(registry, 24) << std::endl;

  removeStudent(registry, 103);
  printRegistry(registry);

  deleteRegistry(registry);
  return 0;
}
