// ======================================
// RealSoft OS — Autenticador PAM
// Centraliza a lógica de login
// Reutilizável: Tela Login + Terminal
// ======================================
#ifndef PAMAUTHENTICATOR_H
#define PAMAUTHENTICATOR_H

#include <string>
#include "pam_config.h"

class PamAuthenticator {
public:
    PamAuthenticator();
    ~PamAuthenticator();

    // ======================================
    // Retorna: true = PAM_SUCCESS
    // ======================================
    bool authenticate(const std::string& username,
                      const std::string& password);

    // ======================================
    // Mensagem de erro amigável para exibir na GUI
    // ======================================
    std::string lastError() const;

    // ======================================
    // Código de retorno bruto do PAM
    // ======================================
    int lastResultCode() const;

private:
    struct PrivateData;
    PrivateData* d;
};

#endif // PAMAUTHENTICATOR_H