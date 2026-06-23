# Makefile — Mini Command Line Shell
# OS Project — Suleman Saqib
# Air University, Islamabad

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LIBS     = -lpthread

TARGET = SulemanShell

SRCS = main.cpp \
       shell.cpp \
       process.cpp \
       jobs.cpp \
       ipc.cpp \
       sync.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)
	@echo ""
	@echo "====================================="
	@echo " Build successful! Run:  ./SulemanShell"
	@echo "====================================="

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
	@echo "Cleaned!"

rebuild: clean all
