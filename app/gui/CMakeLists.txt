set(APB_GUI_SOURCES
  "main.cpp"
  "backend/AppController.h"
  "backend/AppController.cpp"
  "backend/AppControllerFiles.cpp"
  "backend/AppControllerRun.cpp"
  "backend/PreviewTableModel.h"
  "backend/PreviewTableModel.cpp"
  "backend/ErrorListModel.h"
  "backend/ErrorListModel.cpp"
)

set(APB_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/StatusBadge.qml"
  "qml/DropCard.qml"
  "qml/ModuleField.qml"
  "qml/PreviewRow.qml"
  "qml/PreviewTable.qml"
  "qml/CodeView.qml"
  "qml/ErrorItem.qml"
  "qml/ErrorDialog.qml"
  "qml/TopBar.qml"
  "qml/FileBar.qml"
  "qml/Workspace.qml"
  "qml/EmptyState.qml"
  "qml/AppDialogs.qml"
  "qml/Main.qml"
)

foreach(qml_file IN LISTS APB_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_executable(apb_reg_generator_gui MANUAL_FINALIZATION ${APB_GUI_SOURCES})
target_include_directories(apb_reg_generator_gui PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}")
qt_add_qml_module(apb_reg_generator_gui
  URI ApbApp
  VERSION 1.0
  QML_FILES ${APB_QML_FILES}
)
target_link_libraries(apb_reg_generator_gui PRIVATE
  apb_core Qt6::Core Qt6::Quick)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(apb_reg_generator_gui PRIVATE Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(apb_reg_generator_gui PRIVATE Qt6::QuickDialogs2)
endif()
qt_finalize_executable(apb_reg_generator_gui)
