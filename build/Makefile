# Nom de l'exécutable final
TARGET = sokoban

# Compilateur
CXX = g++

# Options de compilation
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# Bibliothèques à lier
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lncurses
# Liste des fichiers sources
SRCS = ../mainGraphic.cc $(wildcard ../src/*.cc)

# Liste des fichiers objets (on remplace .cc par .o)
OBJS = $(SRCS:.cc=.o)

# Règle par défaut : construire l'exécutable
all: $(TARGET)

# Liaison des fichiers objets pour créer l'exécutable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilation de chaque fichier .cc en .o
%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Nettoyage des fichiers temporaires
clean:
	rm -f ../src/*.o ../*.o *.o $(TARGET)

# Pour éviter les conflits avec des fichiers du même nom
.PHONY: all clean