cmake_minimum_required(VERSION 3.22)
project(JuegoTerror LANGUAGES CXX)

# Estándar obligatorio para SFML 3
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Si instalaste SFML 3 en una ruta personalizada (no dentro de C:/mingw64),
# descomenta la siguiente línea y pon la ruta raíz de tu carpeta SFML:
# set(CMAKE_PREFIX_PATH "C:/Ruta/A/Tu/SFML-3.0.1")

# Buscar los módulos necesarios de SFML 3
find_package(SFML 3.0 COMPONENTS Graphics Window System Audio REQUIRED)

# Recopilar automáticamente todos los archivos .cpp dentro de src/
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Crear el ejecutable
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(${PROJECT_NAME} ${SOURCES})

# Indicar dónde están tus propios archivos .hpp
target_include_directories(${PROJECT_NAME} PRIVATE include)

# Enlazar las librerías de SFML
target_link_libraries(${PROJECT_NAME} PRIVATE 
    SFML::Graphics 
    SFML::Window 
    SFML::System 
    SFML::Audio
)

# Optimizaciones de velocidad si compilas en modo Release (vital para raycasting)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(${PROJECT_NAME} PRIVATE -O3)
endif()