#
#                                                %@@@
#                                           -@@@@@@@@@@@@=
#                                       #@@@@@@@*    *@@@@@@@%
#                                  :@@@@@@@@:            :@@@@@@@@-
#                              *@@@@@@@#                      #@@@@@@@#
#                         .@@@@@@@@-                              -@@@@@@@@:
#                     +@@@@@@@%                                        %@@@@@@@*
#                 @@@@@@@@=                                                =@@@@@@@@.
#            =@@@@@@@@                         .@@@@@@:                         @@@@@@@@+
#         =@@@@@@+                            :@@@@@@@@-                            +@@@@@@@:
#         @@@@@@@=                            :@@@@@@@@-                            =@@@@@@@-
#         @@:+@@@@@@@%                         :@@@@@@:                         %@@@@@@@+.@@
#         ++     .@@@@@@@@-                                                -@@@@@@@@.     ++
#                     *@@@@@@@#                                        #@@@@@@@*
#         ==              :@@@@@@@@:                              :@@@@@@@@:              ==
#         @@                   #@@@@@@@*                      *@@@@@@@#                   @@
#         @@                       -@@@@@@@@.            .@@@@@@@@-                       @@
#                                       %@@@@@@@+    +@@@@@@@%
#                                           =@@@@@@@@@@@@=
#         @@                                     @@@@                                     @@
#         @@                                     +@@*                                     @@
#         ++                                 #@@@@@@@@@@#                                 ++
#                                       :@@@@@@@      @@@@@@@:
#         ==                        *@@@@@@+      ==      +@@@@@@*                        ==
#         @@                   .@@@@@@@.          @@          .@@@@@@@:                   @@
#         @@               +@@@@@@*               @@               *@@@@@@+               @@
#                      @@@@@@@:                                        :@@@@@@@.
#                 =@@@@@@#                                                  #@@@@@@=
#         @@  %@@@@@@-                            @@                            -@@@@@@%  @@
#         @@@@@@%                                 @@                                 %@@@@@@.
#         -@@@@@%                                 ++                                 #@@@@@@
#             @@@@@@@-                                                          :@@@@@@@
#                 +@@@@@@#                        ==                        *@@@@@@+
#                     .@@@@@@@:                   @@                   :@@@@@@@.
#                          *@@@@@@*               @@               +@@@@@@*
#                              :@@@@@@@.                      .@@@@@@@:
#                                   #@@@@@@+              =@@@@@@#
#                                       -@@@@@@@  @@  %@@@@@@-
#                                            %@@@@@@@@@@%
#                                                =@@=
#				
#				
#				 .d88888b.                         8888888b. 888                         
#				d88P" "Y88b                        888   Y88b888                         
#				888     888                        888    888888                         
#				888     88888888b. 888  888888  888888   d88P888 8888b. 88888b.  .d88b.  
#				888     888888 "88b888  888`Y8bd8P'8888888P" 888    "88b888 "88bd8P  Y8b 
#				888     888888  888888  888  X88K  888       888.d888888888  88888888888 
#				Y88b. .d88P888  888Y88b 888.d8""8b.888       888888  888888  888Y8b.     
#				 "Y88888P" 888  888 "Y88888888  888888       888"Y888888888  888 "Y8888  
#				                        888                                              
#				                   Y8b d88P                                              
#				                    "Y88P"
#######################################################################################################
# Project team: Sepvio
# Author: Mohamed Hafez AbdelAal
# Author contact: Embedded Software & ROS Engineer
#	[Description]
# This Makefile builds the C++ sources in src/ with g++ using C++17 and
# outputs the executable to bin/app. Run `make run` to build and launch it.
# `clean` is declared phony, but no clean recipe is currently defined.
#######################################################################################################

CXX 		:= g++
CXXFLAGS 	:= -std=c++17 -Wall -Wextra
EXEC		:= bin/app
HDRS		:= $(wildcard inc/*.hpp inc/*.h)
SRCS		:= $(wildcard src/*.cpp)

.PHONY: build run clean help

build: $(EXEC)

$(EXEC): $(SRCS) $(HDRS)
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(SRCS) -o $@

run:
	@if [ -x $(EXEC) ]; then \
		$(EXEC); \
	else \
		echo "Executable $(EXEC) not found. Run 'make build' first."; \
		exit 1; \
	fi

clean:
	@rm -rf bin

help:
	@echo "Available targets:"
	@echo "  build  - Build the executable file"
	@echo "  run    - Run the executable (build it first with 'make build')"
	@echo "  clean  - Remove the built executable"
	@echo "  help   - Show this help message"