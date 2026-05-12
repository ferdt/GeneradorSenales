import os

def main():
    html_path = "data/index.html"
    out_path = "WebUI.h"

    if not os.path.exists(html_path):
        print(f"Error: {html_path} no encontrado.")
        return

    with open(html_path, "r", encoding="utf-8") as f:
        html_content = f.read()

    # Escapar barras invertidas, comillas y saltos de línea para el string C++
    html_content = html_content.replace('\\', '\\\\')
    html_content = html_content.replace('"', '\\"')
    html_content = html_content.replace('\n', '\\n"\n"')

    header_content = f"""#ifndef WEB_UI_H
#define WEB_UI_H

const char* INDEX_HTML = 
"{html_content}";

#endif // WEB_UI_H
"""

    with open(out_path, "w", encoding="utf-8") as f:
        f.write(header_content)
    
    print(f"¡UI empaquetada con éxito en {out_path}!")

if __name__ == "__main__":
    main()
