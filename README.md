# MAWE TI Fone — Softphone SIP White-Label (Baseado em MicroSIP GPLv2)

Compilação própria em C++ (áudio-only, sem dependências de DLLs externas) com identidade visual da **MAWE TI**, compilada automaticamente na nuvem via **GitHub Actions** (`windows-latest` + Visual Studio 2022 + PJSIP 2.14.1 + SQLiteCpp).

## Personalizações aplicadas
- **Nome e empresa:** `MAWE TI Fone` / `MAWE TI - mawe.com.br`
- **Ícone oficial:** logo multi-resolução da MAWE TI embutido no `.exe` (`microsip/res/microsip.ico`)
- **Cores dos botões:** Verde MAWE (`#22c55e`) para ligar e Carmim MAWE (`#d9364e`) para desligar
- **Links de menu/ajuda:** apontando para `mawe.com.br`, `pabx.mawe.com.br` e `suporte.mawe.com.br` (verificação externa de versão desativada)
- **Áudio-only (Lite):** sem dependências de `avcodec-60.dll` / FFmpeg
- **Pacote pronto em PT-BR:** acompanha `langpack_ptbr.txt` e `microsip.ini` pré-configurado

## Como compilar e baixar o `.exe` (White-Label incluso!)
1. Suba este repositório para sua conta no GitHub (público ou privado).
2. Abra a aba **Actions** → **Build MAWE TI Fone (Windows)**.
3. O build roda automaticamente a cada `push` na branch `main` — ou clique em **Run workflow** para gerar um executável **white-label personalizado para qualquer cliente** (basta preencher nome do app, empresa e URLs!).
4. Ao terminar (~5–8 min), baixe o arquivo **`MAWE-TI-Fone-Portatil.zip`** em **Artifacts**.

## Licença
Baseado no código-fonte oficial do MicroSIP 3.23.7 sob **GNU GPL v2**.
