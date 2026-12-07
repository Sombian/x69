cmake_minimum_required(VERSION 3.24)

include(CheckSourceRuns)

project(x69 LANGUAGES CXX)

set(CMAKE_COLOR_MAKEFILE ON)
set(CMAKE_COLOR_DIAGNOSTICS ON)

set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERIFY_INTERFACE_HEADER_SETS ON)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

set(IF_MSVC "$<CXX_COMPILER_ID:MSVC>") # microslop <3
set(IF_GNUC "$<CXX_COMPILER_ID:GNU,Clang,AppleClang>")

add_compile_options("$<${IF_MSVC}:/Zi;/W4;/sdl;/FS;/MP;/JMC;/RTC1>"
                    "$<${IF_GNUC}:-g;-fjmc;-Wall;-Wextra;-Wpedantic>")

foreach(FLAG fuzzer;address;undefined)
	if(MSVC)
		set(argv "/fsanitize=${FLAG}")
	else()
		set(argv "-fsanitize=${FLAG}")
	endif()

	set(CMAKE_REQUIRED_FLAGS "${argv}")

	# test if compiler can compile & link a w/ AddressSanitizer
	check_source_runs(CXX [[int main(){return;}]] ASAN_${FLAG})

	if(ASAN_${FLAG})
		add_link_options("${argv}")
		add_compile_options("${argv}")
		message(STATUS "${ESC}[1m/fsanitize=${FLAG}${ESC}[22m")
	else()
		# add_link_options("${argv}")
		# add_compile_options("${argv}")
		message(STATUS "${ESC}[9m/fsanitize=${FLAG}${ESC}[29m")
	endif()
endforeach()

file(CREATE_LINK "${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json"
                 "${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json" SYMBOLIC)
if(MSVC)
	get_filename_component(WIN32_CURRENT_VS2026_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)

	file(CREATE_LINK "${WIN32_CURRENT_VS2026_DIR}/clang_rt.asan_dynamic-x86_64.dll"
	                 "${CMAKE_CURRENT_BINARY_DIR}/clang_rt.asan_dynamic-x86_64.dll" SYMBOLIC)
endif()

#----------#
#  𝑓 -> ?  #
#----------#

file(GLOB GIT_MOD LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/pkg/*")
file(GLOB x69_MOD LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*")

add_library(CLANGD_FIX OBJECT EXCLUDE_FROM_ALL)

target_compile_options(CLANGD_FIX PRIVATE $<${IF_MSVC}:/Zs;/Bt+> # <3
                                          $<${IF_GNUC}:-fsyntax-only>)

function(x69_init_feat PKG)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/${PKG})

	add_library(${PKG} INTERFACE) # header-only library
	target_compile_features(${PKG} INTERFACE cxx_std_23)
	target_include_directories(${PKG} INTERFACE ${DIR})

	file(GLOB_RECURSE SRC CONFIGURE_DEPENDS "${DIR}/*.c" "${DIR}/*.cc"
	                                        "${DIR}/*.h" "${DIR}/*.hh")

	foreach(HPP ${SRC})
		set_source_files_properties(${HPP} PROPERTIES LANGUAGE CXX
			# fix: CLANGD discovery & POISON definition; code style
			COMPILE_OPTIONS "-I${DIR}" COMPILE_DEFINITIONS "POISON")
	endforeach()
	# let CLANGD LSP aware of the header(s)
	target_sources(CLANGD_FIX PRIVATE ${SRC})
endfunction()

function(x69_init_test PKG)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/test/${PKG})

	add_executable(test_${PKG} "${DIR}/test.cc")

	target_link_libraries(test_${PKG} PRIVATE ${PKG})

	target_compile_options(test_${PKG} PRIVATE $<${IF_MSVC}:/FI x69/${PKG}.hh> # <3
	                                           $<${IF_GNUC}:-include x69/${PKG}.hh>)

	set_target_properties(test_${PKG} PROPERTIES VS_GLOBAL_EnableMicrosoftCodeAnalysis true
	                                             VS_GLOBAL_EnableClangTidyCodeAnalysis true
	                                  # uniform dev environment
	                                  DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endfunction()

#----------#
#  (init)  #
#----------#

foreach(PATH ${GIT_MOD})
	if(IS_DIRECTORY ${PATH})
		  get_filename_component(NAME ${PATH} NAME)
		# get_filename_component(FOLD ${PATH} PATH)

		add_subdirectory(${PATH} SYSTEM)

		# message(STATUS "use (${NAME})")
	endif()
endforeach()

foreach(PATH ${x69_MOD})
	if(IS_DIRECTORY ${PATH})
		  get_filename_component(NAME ${PATH} NAME)
		# get_filename_component(FOLD ${PATH} PATH)

		x69_init_feat(${NAME}) # expands
		x69_init_test(${NAME}) # expands

		message(STATUS "init {x69::${NAME}}")
	endif()
endforeach()

#----------#
# deps.txt #
#----------#

foreach(PATH ${x69_MOD})
	if(IS_DIRECTORY ${PATH})
		  get_filename_component(NAME ${PATH} NAME)
		# get_filename_component(FOLD ${PATH} PATH)

		set(FEAT_TXT "${CMAKE_SOURCE_DIR}/src/${NAME}/deps.txt")

		if(EXISTS ${FEAT_TXT})
			file(STRINGS ${FEAT_TXT} FEAT_DEPS)

			set_property(DIRECTORY APPEND PROPERTY
			CMAKE_CONFIGURE_DEPENDS "${FEAT_TXT}")

			foreach(DEP ${FEAT_DEPS})
				string(STRIP ${DEP} DEP)
				if(NOT DEP MATCHES "^#" AND NOT DEP STREQUAL "")
					target_link_libraries(${NAME} INTERFACE ${DEP})
				endif()
			endforeach()
		endif()

		set(TEST_TXT "${CMAKE_SOURCE_DIR}/test/${NAME}/deps.txt")

		if(EXISTS ${TEST_TXT})
			file(STRINGS ${TEST_TXT} TEST_DEPS)

			set_property(DIRECTORY APPEND PROPERTY
			CMAKE_CONFIGURE_DEPENDS "${TEST_TXT}")

			foreach(DEP ${TEST_DEPS})
				string(STRIP ${DEP} DEP)
				if(NOT DEP MATCHES "^#" AND NOT DEP STREQUAL "")
					target_link_libraries(test_${NAME} PRIVATE ${DEP})
				endif()
			endforeach()
		endif()
	endif()
endforeach()

#----------#
# for ZED! #
#----------#

set(DEBUG_TASK [=[
	{
		"label": "[${CXX}] ${TGT}",
		"request": "launch",
		"adapter": "CodeLLDB",
		"program": "${PROGRAM}",
		"build":
		{
			"args":
			[
				"--build",
				"--preset", "${CXX}",
				"--target", "${TGT}",
			],
			"command": "cmake",
		},
		"initCommands": ["command source $ZED_WORKTREE_ROOT/.lldbinit"],
	},
]=])
set(DEBUG_JSON "")

get_property(SUITE DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY BUILDSYSTEM_TARGETS)

foreach(CXX gcc;clang;vs2026)
	foreach(TGT IN LISTS SUITE)
		if(TGT MATCHES "^test_")
			# $<TARGET_FILE:?> is not sufficient w/ other preset in use
			set(PROGRAM "./out/${CXX}/${TGT}${CMAKE_EXECUTABLE_SUFFIX}")

			string(CONFIGURE "${DEBUG_TASK}"
			TASK) # out = str templ expansion
		
			string(APPEND DEBUG_JSON ${TASK})
		endif()
	endforeach()
endforeach()

file(GENERATE OUTPUT "${CMAKE_SOURCE_DIR}/.zed/debug.json" CONTENT "[\n${DEBUG_JSON}]\n")
