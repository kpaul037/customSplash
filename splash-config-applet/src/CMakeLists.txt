ecm_add_qml_module(splashconfigplugin
    URI "org.kevinpaul.customsplash"
    VERSION 1.0
    GENERATE_PLUGIN_SOURCE
)

target_sources(splashconfigplugin PRIVATE
    splashgenerator.h
    splashgenerator.cpp
)

target_link_libraries(splashconfigplugin PRIVATE
    Qt6::Quick
    Qt6::Qml
    Qt6::Core
    KF6::I18n
)

ecm_finalize_qml_module(splashconfigplugin)