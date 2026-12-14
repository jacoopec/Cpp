QT = C:/Qt/6.12.0/mingw_64
BOOST = C:/Libraries/boost_1_92_0

CXX = g++

CXXFLAGS = -std=c++17 \
           -I$(QT)/include \
           -I$(QT)/include/QtCore \
           -I$(QT)/include/QtGui \
           -I$(QT)/include/QtWidgets \
           -I$(BOOST)

LDFLAGS = -L$(QT)/lib \
          -lQt6Widgets \
          -lQt6Gui \
          -lQt6Core

all:
	$(CXX) main.cpp -o main.exe $(CXXFLAGS) $(LDFLAGS)