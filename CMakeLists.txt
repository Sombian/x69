cmake_minimum_required(VERSION 3.24)

include(CheckSourceRuns)

set(CMAKE_POLICY_DEFAULT_CMP0000 NEW)
set(CMAKE_POLICY_DEFAULT_CMP0069 NEW)

project(x69 LANGUAGES CXX)

set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_COLOR_MAKEFILE ON)
set(CMAKE_COLOR_DIAGNOSTICS ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERIFY_INTERFACE_HEADER_SETS ON)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION OFF)

set(CMAKE_C_USE_RESPONSE_FILE_FOR_OBJECTS OFF)
set(CMAKE_C_USE_RESPONSE_FILE_FOR_INCLUDES OFF)

set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS OFF)
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_INCLUDES OFF)

set(CXX_MSVC "$<CXX_COMPILER_ID:MSVC>") # microslop <3
set(CXX_UNIX "$<CXX_COMPILER_ID:GNU,Clang,AppleClang>")

add_compile_options("$<${CXX_MSVC}:/Zi;/W4;/sdl;/FS;/MP;/JMC;/RTC1>"
                    "$<${CXX_UNIX}:-g;-fjmc;-Wall;-Wextra;-Wpedantic>")

file(GLOB GIT_MOD FOLLOW_SYMLINKS LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/pkg/*")
file(GLOB x69_MOD FOLLOW_SYMLINKS LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*")

foreach(FLAG fuzzer;
             address;
             undefined)
	# ^^^^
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

#----------#
#  𝑓 -> ?  #
#----------#

add_library(CLANGD_FIX OBJECT EXCLUDE_FROM_ALL)
# fix; CLANGD "compile_commands.json" discovery
file(CREATE_LINK "${CMAKE_BINARY_DIR}/compile_commands.json"
                 "${CMAKE_SOURCE_DIR}/compile_commands.json" SYMBOLIC)

target_compile_options(CLANGD_FIX PRIVATE $<${CXX_MSVC}:/Zs;/Bt+> # <3
                                          $<${CXX_UNIX}:-fsyntax-only>)

function(x69_init_feat PKG)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/${PKG})

	add_library(${PKG} INTERFACE) # header-only library
	target_compile_features(${PKG} INTERFACE cxx_std_23)
	target_include_directories(${PKG} INTERFACE ${DIR})

	file(GLOB_RECURSE SRC CONFIGURE_DEPENDS "${DIR}/*.c" "${DIR}/*.cc"
	                                        "${DIR}/*.h" "${DIR}/*.hh")

	foreach(_ ${SRC})
		set_source_files_properties(${_} PROPERTIES LANGUAGE CXX
			# fix: CLANGD discovery
			COMPILE_OPTIONS "-I${DIR}" COMPILE_DEFINITIONS "POISON")

		set_property(SOURCE ${_} APPEND PROPERTY COMPILE_OPTIONS
			# fix: deps.txt discovery
			"$<TARGET_PROPERTY:${PKG},INCLUDE_DIRECTORIES>"
			"$<TARGET_PROPERTY:${PKG},INTERFACE_INCLUDE_DIRECTORIES>")

		set_property(SOURCE ${_} APPEND PROPERTY COMPILE_OPTIONS
			# ...copies compile opts
			"$<TARGET_PROPERTY:${PKG},COMPILE_OPTIONS>"
			"$<TARGET_PROPERTY:${PKG},INTERFACE_COMPILE_OPTIONS>")

		set_property(SOURCE ${_} APPEND PROPERTY COMPILE_DEFINITIONS
			# ...copies compile defs
			"$<TARGET_PROPERTY:${PKG},COMPILE_DEFINITIONS>"
			"$<TARGET_PROPERTY:${PKG},INTERFACE_COMPILE_DEFINITIONS>")
	endforeach()
	# make CLANGD LSP aware of the header(s)
	target_sources(CLANGD_FIX PRIVATE ${SRC})
endfunction()

function(x69_init_test PKG)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/test/${PKG})

	add_executable(test_${PKG} "${DIR}/test.cc")

	target_link_libraries(test_${PKG} PRIVATE ${PKG})

	target_compile_options(test_${PKG} PRIVATE $<${CXX_MSVC}:/FI x69/${PKG}.hh> # <3
	                                           $<${CXX_UNIX}:-include x69/${PKG}.hh>)

	set_target_properties(test_${PKG} PROPERTIES VS_GLOBAL_EnableMicrosoftCodeAnalysis true
	                                             VS_GLOBAL_EnableClangTidyCodeAnalysis true
	                                  # uniform dev environment
	                                  DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

	if(MSVC)
		get_filename_component(_ "${CMAKE_CXX_COMPILER}" DIRECTORY)

		add_custom_command(TARGET test_${PKG} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different # deferred file copy..?
		                                                 "${_}/clang_rt.asan_dynamic-x86_64.dll" $<TARGET_FILE_DIR:test_${PKG}>
		                                                 COMMENT "[!] Copying > AddressSanitizer.dll") # why must I manually..?
	endif()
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

		set(FEAT_TXT "${CMAKE_CURRENT_SOURCE_DIR}/src/${NAME}/deps.txt")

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

		set(TEST_TXT "${CMAKE_CURRENT_SOURCE_DIR}/test/${NAME}/deps.txt")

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
		"label": "[$PRESET] $TARGET",
		"request": "launch",
		"adapter": "CodeLLDB",
		"build":
		{
			"args":
			[
				"--build",
				"--preset", "$PRESET",
				"--target", "test_$TARGET"
			],
			"command": "cmake",
		},
		"program": "./out/$PRESET/test_$TARGET.exe",
		"initCommands": ["command source .lldbinit"],
	},
]=])
set(DEBUG_JSON "")

foreach(ITEM gcc;
             msvc;
             clang)
	# ^^^^
	foreach(PATH ${x69_MOD})
		if(IS_DIRECTORY ${PATH})
			  get_filename_component(NAME ${PATH} NAME)
			# get_filename_component(FOLD ${PATH} PATH)

				set(TASK ${DEBUG_TASK}) #copy

				string(REPLACE "$TARGET" ${NAME}
				TASK ${TASK}) # args = out, in

				string(REPLACE "$PRESET" ${ITEM}
				TASK ${TASK}) # args = out, in

				string(APPEND DEBUG_JSON ${TASK})
		endif()
	endforeach()
endforeach()

file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/.zed/debug.json" "[\n${DEBUG_JSON}]\n")
