cmake_minimum_required(VERSION 3.25)
project(SqlQueryBuilder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(libpqxx CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
  "Main.cpp"
  "SqlSelectQueryBuilder.h"
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE libpqxx::pqxx
)
