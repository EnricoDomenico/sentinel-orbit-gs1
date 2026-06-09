# src/web/ — Interface 3D (Globo HUD)

Visualização orbital estilo HUD: globo wireframe + dot-matrix, focos pulsantes,
painel de dados e laudo gerado por IA.

## Executar
```bash
python -m http.server 8000     # Windows: py -m http.server 8000
```
Abra http://localhost:8000. Cole a chave do Gemini na barra do topo para o
laudo gerado por IA (a chave fica apenas no navegador, em localStorage).
