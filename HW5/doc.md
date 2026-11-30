# HW5 — AI Assistance and Development Log

This document records how AI assistance was used while developing HW5. It follows the documentation approach used in the earlier homework doc.md files: identify the topic or code area, summarize the questions asked, describe the guidance received, and distinguish discussion from implementation or testing.

**Scope:** This log covers the HW5 work discussed in ChatGPT conversations around November 28–29, 2026. It is based on the conversation history available and the repository contents on the main branch. It is not a claim that every suggested command or code example below was executed exactly as written.

## Project structure observed in the repository

The current HW5 directory contains the calculator engine, GUI, stylesheets, Makefile, and tests:

- calc.cpp
- element.cpp, element.h
- operation.cpp, operation.h
- parser.cpp, parser.h
- Makefile
- GUI/main.cpp
- GUI/calculatorwindow.cpp, GUI/calculatorwindow.h
- GUI/styles/light.qss
- GUI/styles/midnight.qss
- GUI/styles/obnoxious.qss
- GUI/styles/pink.qss
- testing/

The GUI calls the existing parser to evaluate expressions, rather than implementing a separate arithmetic engine.

## 1. Parser design and expression evaluation

### Questions discussed

- What should the overall flow of the parser look like?
- How should a two-stack expression evaluator work?
- What are the responsibilities of tokenize(), precedence(), applyOperation(), and evaluate()?
- How do these functions work together when parsing an expression?
- What class structure would make sense, and could that structure be represented as a UML-style design?

### Guidance and solutions discussed

The parser was explained as a sequence of stages:

1. **Tokenization:** read the expression and separate numbers, operators, and grouping symbols into tokens.
2. **Precedence:** determine which operators should be applied before others.
3. **Operation application:** take operands and an operator, perform the operation, and produce a result.
4. **Evaluation:** coordinate the stacks and the preceding functions to evaluate the complete expression.

The two-stack approach was discussed in terms of an operand/value stack and an operator stack. Values are pushed as they are encountered; operators are handled according to precedence and parentheses. When an operator already on the stack must be applied before a newly encountered operator, the evaluator pops the required values and operator, applies the operation, and pushes the result.

The intent of these discussions was to understand the responsibilities and flow before working through each implementation line by line. Explanations and proposed class structure were instructional guidance, not a claim that ChatGPT independently authored the parser.

## 2. Qt installation and discovering the available Qt development environment

### Questions discussed

- What commands were used to discover Qt on the system?
- How could the installed Qt version, compiler integration, headers, and libraries be identified?
- How could the Qt Widgets compiler and linker flags be obtained for the Makefile?

### Commands documented during the Qt discovery discussion

The following commands were listed as ways to inspect the local Qt installation and development environment:

~~~bash
qmake --version
qmake-qt5 --version
which qmake6
which qmake-qt5
which qtpaths6
which qtpaths
pkg-config --modversion Qt5Widgets
pkg-config --modversion Qt6Widgets
pkg-config --cflags --libs Qt5Widgets
g++ --version
printenv | grep -i qt
ldconfig -p | grep -i Qt
echo $DISPLAY
~~~

These commands serve different purposes:

- qmake --version and qmake-qt5 --version report the Qt version associated with the available qmake executable.
- which checks whether the named Qt utilities are on the shell's PATH.
- pkg-config checks whether Qt Widgets is discoverable and prints the compiler/linker flags needed by a build.
- g++ --version identifies the C++ compiler.
- printenv and ldconfig can help inspect environment variables and registered Qt libraries.
- echo $DISPLAY checks whether a graphical display environment variable is set; it is a diagnostic clue, not a complete test of GUI availability.

The Qt environment discussed in the conversation was Qt **5.15.9**, with Qt 5 headers and libraries under the system's Qt 5 installation paths. The exact output of every command above is not preserved in the conversation, so this list should be read as the command set documented during troubleshooting, not as a verified transcript of each command being run.

## 3. Learning Qt project kits and creating a first window

### Questions discussed

- When creating a Qt project from a template, what does choosing a **kit** mean?
- Could a complete Qt application be shown independently of the calculator?
- What does each part of a basic Qt application do?
- Could the example include comments explaining the purpose of the application object, window, and event loop?

### Guidance and outcome

A Qt kit was explained as the configured development/build environment used by Qt Creator, including such things as the Qt version, compiler, and build configuration. The discussion then moved to a small standalone Qt Widgets application to make the basic application lifecycle easier to understand before applying it to the calculator.

The first test project was inspected with:

~~~bash
ls -R
~~~

The terminal output shared in the conversation was:

~~~text
.:
main.cpp  qt_test
~~~

The user reported that the simple Qt test application worked. This was an important milestone: it established that a basic Qt GUI could be built and launched in the development environment before integrating the calculator logic.

## 4. Connecting calculator buttons to Qt signals and slots

### Questions discussed

- What should happen when a number button is clicked?
- Would a handler such as ButtonClick or NumberButtonClicked make sense?
- When the plus button is clicked, how does the GUI display the operator while also recording that addition is the pending operation?
- How should the simplified calculator example be extended?

### Guidance and solutions discussed

Qt's signal/slot mechanism was explained as the connection between a widget event and the code that responds to it:

- A button emits its clicked signal.
- A connected slot or lambda runs in response.
- A number-button handler appends the digit to the current expression and updates the display.
- An operator-button handler appends the operator to the expression and updates the display.
- The equals handler passes the accumulated expression to the parser and displays the result.

The distinction between the display and the expression state was emphasized: showing a plus sign is not itself the calculation. The GUI also needs to preserve the expression so that the parser can evaluate it when the user requests the result.

The current GUI/calculatorwindow.cpp reflects this general pattern through NumberButtonClicked(), OperatorButtonClicked(), EqualButtonClicked(), and Qt connect() calls.

## 5. Integrating the GUI with the calculator engine and Makefile

### Questions and issues discussed

- Could the calculator window be started before every GUI detail was complete?
- How should the existing calculator/parser code be connected to the Qt window?
- How should the Makefile build both the command-line calculator and the GUI?
- How should the Qt-specific flags be included?
- Why did the GUI build fail when the Makefile referred to a source filename that did not match the actual file?

### Guidance and solutions discussed

The agreed Makefile organization was:

- Keep one HW5/Makefile.
- Have the default make target build both the command-line calculator and GUI.
- Reuse the calculator engine through the HW5.a static library.
- Provide a make gui target to build only the GUI.
- Use pkg-config to obtain Qt 5 Widgets compiler and linker flags.

The GUI source file in the repository is GUI/calculatorwindow.cpp. During troubleshooting, a mismatch between the filename referenced by the Makefile and the actual GUI source filename was identified; the Makefile needed to refer to the real calculatorwindow.cpp file.

The current Makefile contains these Qt flag definitions:

~~~make
QT_CFLAGS = $(shell pkg-config --cflags Qt5Widgets)
QT_LIBS = $(shell pkg-config --libs Qt5Widgets)
~~~

It also defines a GUI source list and target:

~~~make
GUI_SRC = GUI/main.cpp GUI/calculatorwindow.cpp
GUI_HEADER = GUI/calculatorwindow.h
GUI_TARGET = calculator_gui
~~~

The conversation reached a GUI link-stage problem after the source-name issue was addressed. The exact linker diagnostic is not preserved in the available conversation history, so this log does not guess at its cause or claim that the final GUI link issue was resolved.

Useful build commands associated with the Makefile organization are:

~~~bash
make
make gui
make clean
~~~

These are the intended Makefile entry points; the presence of a target in the Makefile does not by itself establish that each command was successfully run during the conversation.

## 6. Qt Style Sheets (QSS)

### Questions discussed

- Why might a QSS rule fail to work even though it resembles CSS?
- Are properties such as opacity and repeating-linear-gradient() supported in Qt Style Sheets?
- How should QSS files be included in the Makefile?

### Example examined

The user shared a stylesheet rule containing:

~~~css
QWidget {
    background-color: #ece359;
    opacity: 0.8;
    background: repeating-linear-gradient(
        -45deg,
        #16aad9 0,
        #16aad9 3px,
        transparent 3px,
        transparent 6px,
        #6cdb14 6px,
        #6cdb14 9px
    );
}
~~~

### Guidance and solutions discussed

Qt Style Sheets resemble CSS, but they are not a complete implementation of browser CSS. In particular, QWidget QSS does not generally support the CSS opacity property or CSS's repeating-linear-gradient() syntax. A stylesheet can therefore be syntactically familiar while still containing properties that Qt does not implement.

The distinction between compiling and loading a stylesheet was also discussed:

- A .qss file is not a C++ source file and should not be added to the compiler's C++ source list.
- The application can load a QSS file at runtime, for example with QFile, and apply its contents with setStyleSheet().
- If styles need to be bundled into the application rather than loaded from a relative filesystem path, Qt's resource system (.qrc) is an option.

The current GUI source includes a ChangeTheme() function that opens GUI/styles/<theme>.qss and applies the file contents with setStyleSheet(). The repository currently contains four themes: light.qss, pink.qss, midnight.qss, and obnoxious.qss.

## 7. Current GUI features visible in the repository

The current GUI implementation contains:

- A read-only expression display.
- Digit buttons, decimal point, parentheses, arithmetic operators, modulo, clear, unary sign, and equals buttons.
- A toolbar with an Appearance menu and a Function menu.
- Theme actions connected to ChangeTheme().
- An equals handler that converts the expression to std::string, calls Parser::Parse(), and displays the returned Element value.
- A menu action that displays a tutorial-video URL in a message box.

These are observations of the current repository files. They should not be interpreted as proof that every feature was individually tested during the conversations.

## 8. Terminal commands and evidence: what is known versus suggested

### Command and output explicitly shared in the conversation

The user ran ls -R in the standalone Qt test directory ~/qt_test. The displayed output was:

~~~text
cheyenne:~/qt_test$ ls -R
.:
main.cpp  qt_test
cheyenne:~/qt_test$
~~~

The user then reported that the Qt test application worked.

### Commands discussed as useful build or diagnostic commands

~~~bash
qmake --version
qmake-qt5 --version
pkg-config --modversion Qt5Widgets
pkg-config --cflags --libs Qt5Widgets
g++ --version
printenv | grep -i qt
which qmake6
which qmake-qt5
which qtpaths6
which qtpaths
ldconfig -p | grep -i Qt
echo $DISPLAY
make
make gui
make clean
ls -R
~~~

The Qt discovery commands are recorded above because they were part of the Qt environment discussion. The build commands are included as the intended Makefile workflow. Unless a command and its output are explicitly preserved above, this document does not assert that it was executed successfully.

## 9. Summary of assistance and responsibility

AI assistance during HW5 was primarily used for explanation, design discussion, troubleshooting, and build-system guidance:

- Understanding parser stages and the two-stack evaluation flow.
- Learning the Qt kit concept and the structure of a basic Qt Widgets application.
- Understanding signals/slots and how button events update calculator state.
- Planning the connection between the GUI and the existing parser.
- Diagnosing the GUI source filename mismatch in the Makefile.
- Understanding Qt 5 Widgets compiler/linker flags.
- Distinguishing Qt Style Sheets from browser CSS and deciding how QSS files should be loaded.

The user made the implementation and testing decisions. Examples and proposed changes from ChatGPT are recorded as guidance; repository contents and user-reported test results are identified separately so that suggested work is not mistaken for completed work.
