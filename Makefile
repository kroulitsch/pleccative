CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic -O2 -Iinclude

TARGET = pleccative
IMGNAMES = mandelbrot_tripod mandelbrot_circulant

SRCDIR = src
OBJDIR = build

SRCS = $(wildcard $(SRCDIR)/*.cpp)
OBJS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

PPMS = $(IMGNAMES:=.ppm)
IMAGES = $(IMGNAMES:=.png)

.PHONY: all run render clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

$(PPMS): $(TARGET)
	./$(TARGET)

%.png: %.ppm
	ffmpeg -y -loglevel error -i $< $@

render: $(IMAGES)


clean:
	rm -rf $(OBJDIR) $(TARGET) $(PPMS) $(IMAGES)