CPPFLAGS := -D_DEBUG -D_EJUDGE_CLIENT_SIDE -I./include
CXXFLAGS := -std=c++17 -Wall -Wextra -Wshadow -Winit-self -Wredundant-decls \
            -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code \
            -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ \
            -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy \
            -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers \
            -Wlogical-op -Wno-missing-field-initializers -Wnon-virtual-dtor \
            -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=8192 \
            -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings \
            -Werror=vla -Wold-style-cast -Wzero-as-null-pointer-constant \
            -Wsuggest-override -Wuseless-cast -g

CXX := g++
OBJS := $(patsubst source/%.cpp, objects/%.o, $(wildcard source/*.cpp))

OBJS_NO_MAIN := $(filter-out objects/main.o, $(OBJS))
TEST_OBJS := $(patsubst tests/%.cpp, objects/test_%.o, $(wildcard tests/*.cpp))

.PHONY: all clean test

all: do

do: $(OBJS)
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) $^ -o $@

test: test_do
	@echo "Запуск тестов..."
	@./test_do

test_do: $(OBJS_NO_MAIN) $(TEST_OBJS)
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) $^ -o $@

objects/%.o: source/%.cpp | objects 
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

objects/test_%.o: tests/%.cpp | objects
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

objects:
	@mkdir -p objects

clean:
	@rm -rf objects do test_do