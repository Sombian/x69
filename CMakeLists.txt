cmake_minimum_required(VERSION 3.24)

include(CheckSourceRuns)

project(x69 LANGUAGES C CXX)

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

foreach(flag fuzzer;address;undefined)
	if(MSVC)
		set(arg "/fsanitize=${flag}")
	else()
		set(arg "-fsanitize=${flag}")
	endif()

	set(CMAKE_REQUIRED_QUIET TRUE)
	set(CMAKE_REQUIRED_FLAGS ${arg})

	# test if compiler can compile & link a w/ AddressSanitizer
	check_source_runs(CXX [[int main(){return;}]] asan_${flag})

	if(asan_${flag})
		add_link_options("${arg}")
		add_compile_options("${arg}")
		# message(STATUS "${ESC}[1m/fsanitize=${flag}${ESC}[22m")
	else()
		# add_link_options("${arg}")
		# add_compile_options("${arg}")
		# message(STATUS "${ESC}[9m/fsanitize=${flag}${ESC}[29m")
	endif()
endforeach()

file(CREATE_LINK "${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json"
                 "${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json" SYMBOLIC)
if(MSVC)
	get_filename_component(WIN32_CURRENT_VS2026_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)

	file(CREATE_LINK "${WIN32_CURRENT_VS2026_DIR}/clang_rt.asan_dynamic-x86_64.dll"
	                 "${CMAKE_CURRENT_BINARY_DIR}/clang_rt.asan_dynamic-x86_64.dll" SYMBOLIC)
endif()

#------------#
# gitmodules #
#------------#

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.gitmodules") # optional..?
	file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/.gitmodules" gitmodules)
	foreach(string IN LISTS gitmodules)
		string(STRIP "${string}" string)
		if(string MATCHES "^path[ \t]*=[ \t]*(.+)$")
			if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${CMAKE_MATCH_1}/CMakeLists.txt")
				add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/${CMAKE_MATCH_1}" SYSTEM)
			endif()
		endif()
	endforeach()
endif()

#------------#
# {function} #
#------------#

add_library(CLANGD_FIX OBJECT EXCLUDE_FROM_ALL)

target_compile_options(CLANGD_FIX PRIVATE $<${IF_MSVC}:/Zs;/Bt+> # <3
                                          $<${IF_GNUC}:-fsyntax-only>)

function(new_feat ID)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/${ID})

	add_library(${ID} INTERFACE) # header-only library
	add_library(x69::${ID} ALIAS ${ID}) # library alias
	target_compile_features(${ID} INTERFACE cxx_std_23)
	target_include_directories(${ID} INTERFACE ${DIR})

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

function(new_test ID)
	set(DIR ${CMAKE_CURRENT_SOURCE_DIR}/test/${ID})

	add_executable(test_${ID} "${DIR}/test.cc")

	target_link_libraries(test_${ID} PRIVATE ${ID})

	target_compile_options(test_${ID} PRIVATE $<${IF_MSVC}:/FI x69/${ID}.hh> # <3
	                                          $<${IF_GNUC}:-include x69/${ID}.hh>)

	set_target_properties(test_${ID} PROPERTIES VS_GLOBAL_EnableMicrosoftCodeAnalysis true
	                                            VS_GLOBAL_EnableClangTidyCodeAnalysis true
	                                 # uniform dev environment
	                                 DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endfunction()

#------------#
# int main() #
#------------#

file(GLOB PKGs LIST_DIRECTORIES true # should be reliable enough..?
               CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*")

foreach(DIR ${PKGs})
	if(IS_DIRECTORY "${DIR}" AND EXISTS "${DIR}/x69")
		# confirms "./src/<ID>/x69/<ID.hh>"..?
		get_filename_component(ID ${DIR} NAME)

		new_feat(${ID})
		new_test(${ID})

		message(STATUS "[feat, test] := ${ID}")
	endif()
endforeach()

#------------#
# {deps.txt} #
#------------#

foreach(DIR ${PKGs})
	if(IS_DIRECTORY "${DIR}" AND EXISTS "${DIR}/x69")
		# confirms "./src/<ID>/x69/<ID.hh>"..?
		get_filename_component(ID ${DIR} NAME)

		set(TXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/${ID}/deps.txt")

		if(EXISTS "${TXT_DIR}")
			file(STRINGS "${TXT_DIR}" deps_txt)

			set_property(DIRECTORY APPEND PROPERTY
			CMAKE_CONFIGURE_DEPENDS "${TXT_DIR}")

			foreach(string IN LISTS deps_txt)
				string(STRIP "${string}" string)
				if(NOT string MATCHES "^#" AND NOT string STREQUAL "")
					target_link_libraries(${ID} INTERFACE ${string})
				endif()
			endforeach()
		endif()

		set(TXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/test/${ID}/deps.txt")

		if(EXISTS "${TXT_DIR}")
			file(STRINGS "${TXT_DIR}" deps_txt)

			set_property(DIRECTORY APPEND PROPERTY
			CMAKE_CONFIGURE_DEPENDS "${TXT_DIR}")

			foreach(string IN LISTS deps_txt)
				string(STRIP "${string}" string)
				if(NOT string MATCHES "^#" AND NOT string STREQUAL "")
					target_link_libraries(test_${ID} PRIVATE ${string})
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
			# $<TARGET_FILE> is not sufficient if other preset is in use
			set(PROGRAM "./out/${CXX}/${TGT}${CMAKE_EXECUTABLE_SUFFIX}")

			string(CONFIGURE "${DEBUG_TASK}"
			TASK) # out = str templ expansion

			string(APPEND DEBUG_JSON ${TASK})
		endif()
	endforeach()
endforeach()

file(GENERATE OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/.zed/debug.json" CONTENT "[\n${DEBUG_JSON}]\n")
