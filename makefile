CC = g++
BUILD_DIR = build
SRC_DIR = src
INCLUDE_DIR = include
CFLAG = -std=c++11 -Wall -I$(INCLUDE_DIR) -g
EXECUTABLE_FILE = utaste.out

all: $(BUILD_DIR) $(EXECUTABLE_FILE)

$(BUILD_DIR) :
	mkdir -p $(BUILD_DIR)

OBJECTS = \
	$(BUILD_DIR)/main.o \
	$(BUILD_DIR)/Discount.o \
	$(BUILD_DIR)/District.o \
	$(BUILD_DIR)/User.o \
	$(BUILD_DIR)/Exceptions.o \
	$(BUILD_DIR)/System.o \
	$(BUILD_DIR)/my_server.o \
	$(BUILD_DIR)/Restaurant.o \
	$(BUILD_DIR)/response.o \
	$(BUILD_DIR)/request.o \
	$(BUILD_DIR)/utilities.o \
	$(BUILD_DIR)/server.o \
	$(BUILD_DIR)/handlers.o \
	$(BUILD_DIR)/route.o \

$(EXECUTABLE_FILE): $(OBJECTS)
	$(CC) $(CFLAG) $(OBJECTS) -o $(EXECUTABLE_FILE)
#-------------------

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp $(INCLUDE_DIR)/System.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/main.cpp -o $(BUILD_DIR)/main.o
$(BUILD_DIR)/System.o: $(SRC_DIR)/System.cpp $(INCLUDE_DIR)/System.hpp $(INCLUDE_DIR)/Exceptions.hpp $(INCLUDE_DIR)/User.hpp $(INCLUDE_DIR)/Restaurant.hpp $(INCLUDE_DIR)/District.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/System.cpp -o $(BUILD_DIR)/System.o


#-------------------

$(BUILD_DIR)/Discount.o: $(SRC_DIR)/Discount.cpp $(INCLUDE_DIR)/Discount.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/Discount.cpp -o $(BUILD_DIR)/Discount.o

$(BUILD_DIR)/Exceptions.o: $(SRC_DIR)/Exceptions.cpp $(INCLUDE_DIR)/Exceptions.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/Exceptions.cpp -o $(BUILD_DIR)/Exceptions.o

$(BUILD_DIR)/District.o: $(SRC_DIR)/District.cpp $(INCLUDE_DIR)/District.hpp $(INCLUDE_DIR)/Discount.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/District.cpp -o $(BUILD_DIR)/District.o

$(BUILD_DIR)/Restaurant.o: $(SRC_DIR)/Restaurant.cpp $(INCLUDE_DIR)/Restaurant.hpp $(INCLUDE_DIR)/District.hpp $(INCLUDE_DIR)/User.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/Restaurant.cpp -o $(BUILD_DIR)/Restaurant.o

$(BUILD_DIR)/User.o: $(SRC_DIR)/User.cpp $(INCLUDE_DIR)/User.hpp
	$(CC) $(CFLAG) -c $(SRC_DIR)/User.cpp -o $(BUILD_DIR)/User.o


#-------------------

$(BUILD_DIR)/response.o: utils/response.cpp utils/response.hpp utils/include.hpp
	$(CC) $(CF) -c utils/response.cpp -o $(BUILD_DIR)/response.o

$(BUILD_DIR)/request.o: utils/request.cpp utils/request.hpp utils/include.hpp utils/utilities.hpp
	$(CC) $(CF) -c utils/request.cpp -o $(BUILD_DIR)/request.o

$(BUILD_DIR)/utilities.o: utils/utilities.cpp utils/utilities.hpp
	$(CC) $(CF) -c utils/utilities.cpp -o $(BUILD_DIR)/utilities.o

$(BUILD_DIR)/server.o: server/server.cpp server/server.hpp server/route.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CC) $(CF) -c server/server.cpp -o $(BUILD_DIR)/server.o

$(BUILD_DIR)/route.o: server/route.cpp server/route.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CC) $(CF) -c server/route.cpp -o $(BUILD_DIR)/route.o

#-------------------

$(BUILD_DIR)/handlers.o: $(SRC_DIR)/handlers.cpp $(INCLUDE_DIR)/handlers.hpp server/server.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CC) $(CF) -c $(SRC_DIR)/handlers.cpp -o $(BUILD_DIR)/handlers.o

$(BUILD_DIR)/my_server.o: $(SRC_DIR)/my_server.cpp $(INCLUDE_DIR)/my_server.hpp server/server.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CC) $(CF) -c $(SRC_DIR)/my_server.cpp -o $(BUILD_DIR)/my_server.o




.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) *.o *.out