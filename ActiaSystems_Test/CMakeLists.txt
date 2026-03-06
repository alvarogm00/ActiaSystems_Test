# CMakeList.txt: proyecto de CMake para ActiaSystems_Test, incluya el origen y defina
# la lógica específica del proyecto aquí.
#

# Agregue un origen al ejecutable de este proyecto.
add_executable (ActiaSystems_Test 
	"ActiaSystems_Test.cpp" 
	"ActiaSystems_Test.h" 
	"Include/IModule.h" 
	"Include/BaseModule.h" 
	"Source/BaseModule.cpp" 
	"Include/Module1.h" 
	"Source/Module1.cpp" 
	"Include/Module2.h" 
	"Source/Module2.cpp" 
	"Include/Module3.h" 
	"Source/Module3.cpp" 
	"Source/Factories.cpp" "Include/Module1Test.h" "Source/Module1Test.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ActiaSystems_Test PROPERTY CXX_STANDARD 20)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ActiaSystems_Test PRIVATE
        -Wall
        -Wextra
        -pthread
    )
    target_link_libraries(ActiaSystems_Test PRIVATE pthread)
endif()