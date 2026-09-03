// ======================================
// RealSoft OS — Implementação PAM
// ======================================
#include "PamAuthenticator.h"
#include <cstring>
#include <cstdlib>
#include <algorithm>

struct PamAuthenticator::PrivateData {
    std::string username;
    std::string password;
    std::string lastError;
    int resultCode;
};

// ======================================
// Estrutura de dados compartilhada com a função de conversa
// ======================================
struct PamConversationData {
    std::string username;
    std::string password;
};

// ======================================
// Função de conversa PAM — responde às solicitações do sistema com segurança defensiva
// ======================================
static int pamConversationFunc(int num_msg,
                               const struct pam_message **msg,
                               struct pam_response **resp,
                               void *appdata_ptr)
{
    if (!appdata_ptr || num_msg <= 0) return PAM_CONV_ERR;

    auto *data = static_cast<PamConversationData*>(appdata_ptr);
    struct pam_response *responses =
        (struct pam_response*)calloc(num_msg, sizeof(struct pam_response));

    if (!responses) return PAM_BUF_ERR;

    for (int i = 0; i < num_msg; ++i) {
        responses[i].resp_retcode = 0;
        responses[i].resp = nullptr;

        if (!msg[i]) continue;

        switch (msg[i]->msg_style) {
        case PAM_PROMPT_ECHO_ON:
            responses[i].resp = strdup(data->username.c_str());
            break;
        case PAM_PROMPT_ECHO_OFF:
            responses[i].resp = strdup(data->password.c_str());
            break;
        default:
            // Limpa alocações parciais em caso de prompt desconhecido para evitar leak
            for (int j = 0; j < i; ++j) {
                free(responses[j].resp);
            }
            free(responses);
            return PAM_CONV_ERR;
        }
        
        // Verifica falha de alocação do strdup
        if (!responses[i].resp) {
            for (int j = 0; j < i; ++j) {
                free(responses[j].resp);
            }
            free(responses);
            return PAM_BUF_ERR;
        }
    }

    *resp = responses;
    return PAM_SUCCESS;
}

// ======================================
// Implementação da classe
// ======================================

PamAuthenticator::PamAuthenticator()
    : d(new PrivateData)
{
    d->resultCode = PAM_SUCCESS;
}

PamAuthenticator::~PamAuthenticator()
{
    delete d;
}

bool PamAuthenticator::authenticate(const std::string &username,
                                    const std::string &password)
{
    d->username = username;
    d->password = password;
    d->lastError.clear();
    d->resultCode = PAM_SUCCESS;

    pam_handle_t *pamh = nullptr;
    
    // Aloca a estrutura de conversação no heap para garantir estabilidade de ponteiro durante o ciclo PAM
    auto *convData = new PamConversationData{username, password};

    struct pam_conv conversation = {
        &pamConversationFunc,
        convData
    };

    int ret = pam_start(PAM_SERVICE_NAME, username.c_str(), &conversation, &pamh);

    if (ret == PAM_SUCCESS)
        ret = pam_authenticate(pamh, PAM_AUTH_FLAGS);

    if (ret == PAM_SUCCESS)
        ret = pam_acct_mgmt(pamh, 0);

    d->resultCode = ret;

    // ├── Tradução de códigos para mensagens amigáveis
    switch (ret) {
    case PAM_SUCCESS:
        d->lastError = PAM_ERR_SUCCESS;
        break;
    case PAM_AUTH_ERR:
    case PAM_USER_UNKNOWN:
        d->lastError = PAM_ERR_USER;
        break;
    case PAM_PERM_DENIED:
        d->lastError = PAM_ERR_PASSWD;
        break;
    case PAM_ACCT_EXPIRED:
        d->lastError = PAM_ERR_ACCT_EXPIRED;
        break;
    case PAM_SYSTEM_ERR:
    case PAM_SERVICE_ERR:
        d->lastError = PAM_ERR_AUTH_DOWN;
        break;
    default:
        d->lastError = PAM_ERR_UNKNOWN;
        break;
    }

    if (pamh) {
        pam_end(pamh, ret);
    }

    // Libera os dados de conversação alocados no heap
    delete convData;

    // Limpeza de segurança: sobrescreve e limpa a senha da memória privada
    std::fill(d->password.begin(), d->password.end(), '\0');
    d->password.clear();

    return (ret == PAM_SUCCESS);
}

std::string PamAuthenticator::lastError() const
{
    return d->lastError;
}

int PamAuthenticator::lastResultCode() const
{
    return d->resultCode;
}