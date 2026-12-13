qt_add_executable(xg-operatoreditor
    main.cpp
    xg-operatoreditor.ui
    xg-operatoreditor.cpp
    LogicParts_src/editArea_UI.cpp
    LogicParts_src/templates.cpp
    LogicParts_src/jsonUtils_src/jsonio.cpp
    LogicParts_src/jsonUtils_src/jsontree_UI.cpp
)

# Make the project's include/ directory available to this target.
target_include_directories(xg-operatoreditor PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
target_compile_options(xg-operatoreditor PRIVATE -Wall -Wextra)

# Use the Widgets module from Qt 6.
target_link_libraries(xg-operatoreditor PRIVATE
    Qt6::Widgets
    )

# Install the executable
install(TARGETS xg-operatoreditor DESTINATION bin)
