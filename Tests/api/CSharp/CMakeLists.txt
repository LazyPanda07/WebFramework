cmake_minimum_required(VERSION 3.27.0)

project(CSharpAPI)

add_custom_target(
	${PROJECT_NAME} ALL
	WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/Tests
	COMMAND dotnet publish Tests.slnx -o ${CMAKE_INSTALL_PREFIX} -p:DebugType=None -p:DebugSymbols=false -p:Configuration=Release -p:Platform=AnyCPU
)
