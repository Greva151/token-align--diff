# VARIABILI

CXX = g++
CXXFLAGS = -std=c++17 -Wextra -Wall -O2
TARGET = aligndiff

# solo i .cpp: gli header non si compilano da soli
SRC = main.cpp $(wildcard src/*.cpp)

# stessa lista con .o al posto di .cpp
OBJ = $(SRC:.cpp=.o)

# per ogni .o il compilatore scrive un .d con gli header che usa
DEP = $(OBJ:.o=.d)

# REGOLE

# prima regola: è quella eseguita da `make` senza argomenti.
# l'eseguibile dipende dai .o e si ottiene collegandoli (linking)
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# ogni .o si ottiene dal suo .cpp, solo compilazione (-c).
# -MMD -MP generano il .d con le dipendenze dagli header
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# include i .d se esistono (il `-` evita l'errore la prima volta)
-include $(DEP)

# compila (se serve) e lancia i test di regressione
.PHONY: test
test: $(TARGET)
	./test/run_tests.sh

.PHONY: clean
clean:
	rm -f $(OBJ) $(DEP) $(TARGET)
