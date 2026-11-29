# Compiler
GPP = g++

# Compilation flags
REQUIRED = -Wall -Wextra -Werror -Wfatal-errors
# You can Modify the Compiler below Compiler 
GPPFlags = $(REQUIRED) -std=c++20
Debug = -g
# QT specific flags
QT_CFLAGS = $(shell pkg-config --cflags Qt5Widgets)
QT_LIBS = $(shell pkg-config --libs Qt5Widgets)

# source and output names
HWNUM = HW5

# Rename this to the name of your main file
SRC = calc.cpp element.cpp operation.cpp parser.cpp
MAIN = calc.cpp
HEADER =  element.h operation.h parser.h
OBJ = element.o operation.o parser.o

#Update this with your first and last name
TARNAME = zoe_lauer

GUI_SRC = GUI/main.cpp GUI/calculatorwindow.cpp
GUI_HEADER = GUI/calculatorwindow.h
GUI_TARGET = calculator_gui
# Target Name. This will be the name of the executable created by running "Make"
TARGET = calculator
# The DEFAULT_GOAL variable will make it so that running "make" without any arguments will run "make calculator"
.DEFAULT_GOAL := all

all: $(TARGET) $(GUI_TARGET)

gui: $(GUI_TARGET)



# compile
$(TARGET): $(HWNUM).a
	$(GPP) $(GPPFlags) -o $(TARGET) $(MAIN) $<

$(GUI_TARGET): $(GUI_SRC) $(GUI_HEADER) $(HWNUM).a
	$(GPP) $(GPPFlags) $(QT_CFLAGS) -o $@ $(GUI_SRC) $(HWNUM).a $(QT_LIBS)

%.o: %.cpp $(HEADER)
	$(GPP) $(GPPFlags) -c $< -o $@

$(HWNUM).a: $(OBJ)
	ar -rcs $(HWNUM).a $^

# clean
# Running make clean should clean up any unnecessary components
clean:
	rm -f $(TARGET) $(GUI_TARGET) *.o *.a
	@echo "Removed all object files."

.PHONY: all gui clean

# Debug option "make debug". This enables the GNU Debugger "gdb"
debug: $(SRC)
	$(GPP) $(GPPFlags) ($SRC) $(Debug) -o $(TARGET)
	@echo "Compiled Debug"

package:
#	tar -c Makefile $(SRC) -f $(HWNUM)_$(TARNAME).tar
# 	Uncomment the Below line when you add headerfiles and comment out the above line
	tar -c Makefile $(SRC) $(HEADER) $(GUI_SRC) $(GUI_HEADER) -f $(HWNUM)_$(TARNAME).tar 
