cmake_minimum_required(VERSION 3.16)
project(realsoft_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ├── Qt6 — Configuração Automática
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# ======================================
# ✅ NOVO: CAMINHOS DE RECURSOS E ÍCONES
# ======================================
set(RESOURCES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources")
set(ICONS_DIR "${RESOURCES_DIR}/icons")
set(WALLPAPERS_DIR "${RESOURCES_DIR}/wallpapers")

add_definitions(
    "-DICONS_PATH=\"${ICONS_DIR}/\""
    "-DWALLPAPERS_PATH=\"${WALLPAPERS_DIR}/\""
    "-DPAM_SERVICE_NAME=\"realsoft-login\""
)

# ======================================
# ✅ NOVO: ARQUIVOS DE RECURSOS
# ======================================
qt6_add_resources(RESOURCES 
    dashboard/resources.qrc
    ui/login/resources.qrc          # ← Recursos da Tela de Login (ícones)
)

# ======================================
# ✅ NOVO: ARQUIVOS FONTES ADICIONADOS
# ======================================
add_executable(realsoft_system
    main.cpp

    # ├── Core (seus arquivos existentes)
    core/configmanager.cpp
    core/appdatabase.cpp
    core/pam/PamAuthenticator.cpp       # ← ✅ NOVO: Autenticação PAM

    # ├── UI (seus arquivos existentes)
    ui/packagemanager.cpp
    ui/controlpanel.cpp
    ui/wallpaperselector.cpp

    # ├── ✅ NOVO: Tela de Login
    ui/login/LoginWindow.cpp
    ui/login/LoginBackground.cpp

    # ├── Dashboard
    dashboard/dashboard.cpp
    dashboard/dashboard.h

    # ├── Desktop
    desktop/desktop.cpp
    desktop/desktop.h

    # ├── Cabeçalhos
    ui/controlpanel.h
    ui/packagemanager.h
    ui/wallpaperselector.h
    ui/login/LoginWindow.h              # ← ✅ NOVO
    core/pam/PamAuthenticator.h         # ← ✅ NOVO
    core/inc/pam_config.h               # ← ✅ NOVO

    ${RESOURCES}
)

# ======================================
# ✅ NOVO: DIRETÓRIOS DE INCLUSÃO
# ======================================
target_include_directories(realsoft_system PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/core/pam/       # ← PAM
    ${CMAKE_CURRENT_SOURCE_DIR}/core/inc/       # ← Configuração centralizada
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/login/       # ← Tela de Login
    ${CMAKE_CURRENT_SOURCE_DIR}/desktop
    ${CMAKE_CURRENT_SOURCE_DIR}/dashboard
)

# ======================================
# ✅ BIBLIOTECAS VINCULADAS
# ======================================
target_link_libraries(realsoft_system PRIVATE 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets 
    pam                                     # ← PAM (libpam.so)
)