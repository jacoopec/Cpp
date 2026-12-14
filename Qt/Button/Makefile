QT = C:/Qt/6.12.0/mingw_64

CXX = g++

CXXFLAGS = -I$(QT)/include \
           -I$(QT)/include/QtCore \
           -I$(QT)/include/QtGui \
           -I$(QT)/include/QtWidgets

LDFLAGS = -L$(QT)/lib -lQt6Widgets -lQt6Gui -lQt6Core

all:
	$(CXX) main.cpp -o main.exe $(CXXFLAGS) $(LDFLAGS)