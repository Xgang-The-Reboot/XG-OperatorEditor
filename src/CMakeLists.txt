qt_add_executable(xg-operatoreditor
    main.cpp
    xg-operatoreditor.ui
    xg-operatoreditor.cpp
)

# Use the Widgets module from Qt 6.
target_link_libraries(xg-operatoreditor PRIVATE Qt6::Widgets)

# Install the executable
install(TARGETS xg-operatoreditor DESTINATION bin)
