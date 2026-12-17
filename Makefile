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

# VERSIONE DI DEBUG

# eseguibile separato, così non si mescola con quello normale
DEBUG_TARGET = aligndiff_debug

# clang++ perché su alcuni sistemi g++ non ha le librerie dei sanitizer
DEBUG_CXX = clang++

# -g                   informazioni di debug (nomi di file e righe negli errori)
# -O1                  poche ottimizzazioni: errori leggibili ma non troppo lento
# -fno-omit-frame-pointer  stack trace completi nei messaggi dei sanitizer
# -fsanitize=address   AddressSanitizer: memoria letta o scritta fuori dai
#                      limiti, usata dopo la delete, doppia delete, leak
# -fsanitize=undefined UBSan: comportamenti indefiniti (overflow di interi con
#                      segno, divisione per zero, puntatori nulli...)
DEBUG_FLAGS = -std=c++17 -Wall -Wextra -g -O1 -fno-omit-frame-pointer \
              -fsanitize=address,undefined

# compila tutti i sorgenti in un colpo solo, senza .o: i .o del debug sono
# diversi da quelli normali e non vanno mescolati. Si ricompila tutto quando
# cambia un .cpp o un .h
$(DEBUG_TARGET): $(SRC) $(wildcard src/*.h)
	$(DEBUG_CXX) $(DEBUG_FLAGS) $(SRC) -o $@

.PHONY: debug
debug: $(DEBUG_TARGET)

# i test di regressione eseguiti sulla versione con i sanitizer: se c'è un
# errore di memoria il programma si ferma, l'output cambia e il test fallisce
.PHONY: test-debug
test-debug: $(DEBUG_TARGET)
	BIN=./$(DEBUG_TARGET) ./test/run_tests.sh

.PHONY: clean
clean:
	rm -f $(OBJ) $(DEP) $(TARGET) $(DEBUG_TARGET)
