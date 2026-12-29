#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <variant>
#include <vector>

using namespace ftxui;

struct Producto {
   std::string name;
   double price;
   int quanty;
};

int BuscarProducto(
    const std::string& nombreDelProducto,
    const std::vector<Producto>& almacen
) {
    for (int i = 0; i < almacen.size(); i++) {
        if (almacen[i].name == nombreDelProducto) {
            int d = i;
            return d;
        }
    }

    return -1;
}

int main() {
   std::vector<Producto> productos;
   std::vector<std::string> opciones = {"Añadir producto", "Ver productos", "Buscar producto", "Salir"};
   int seleccion = 0;
   std::string name_str, price_str, quanty_str, mensaje;
   bool exito = false;

   std::string productoABuscar;
   std::string errorBuscar = "";
   int productoEncontrado = -1;
   bool exito_A;

   std::variant<Producto, std::string> SalidaBuscarProducto;

   auto pantalla = ScreenInteractive::Fullscreen();

   MenuOption opcion_menu;
   opcion_menu.on_enter = [&] {
      if (seleccion == 3) pantalla.Exit();
   };

   auto menu = Menu(&opciones, &seleccion, opcion_menu);

   InputOption opcion_input;
   opcion_input.multiline = false;

   auto input_Buscar_Producto = Input(&productoABuscar, "Nombre del producto", opcion_input);
   auto input_name = Input(&name_str, "Nombre del producto", opcion_input);
   auto input_price = Input(&price_str, "Precio", opcion_input);
   auto input_quanty = Input(&quanty_str, "Cantidad", opcion_input);

   auto boton = Button("Añadir producto", [&] {
      exito = false;
      if (name_str.empty() || price_str.empty() || quanty_str.empty()) {
         mensaje = "Por favor completa todos los campos";
         return;
      }
      try {
         productos.push_back({name_str, std::stod(price_str), std::stoi(quanty_str)});
         name_str.clear();
         price_str.clear();
         quanty_str.clear();
         mensaje = "Producto registrado";
         exito = true;
      } catch (const std::exception&) {
         mensaje = "Precio o cantidad no son números válidos";
      }
   });

   auto botonBuscarProducto = Button("Buscar Producto", [&] {
      if (productoABuscar.empty()) {
         errorBuscar = "ERROR: Button: No estas buscando nada.";
         return;
      }
      productoEncontrado = BuscarProducto(productoABuscar, productos);
      errorBuscar = "Exito";
      exito_A = productoEncontrado >= 0;
   });

   auto formulario = Container::Vertical({input_name, input_price, input_quanty, boton});

   auto pagina_agregar = Renderer(formulario, [&] {
      return vbox({
         text("Registrar nuevo producto") | bold,
         separator(),
         text("Nombre:"), input_name->Render() | border,
         text("Precio:"), input_price->Render() | border,
         text("Cantidad:"), input_quanty->Render() | border,
         boton->Render() | center,
         text(mensaje) | color(exito ? Color::Green : Color::Red),
      });
   });

   auto pagina_ver = Renderer([&] {
      Elements filas = {text("Productos") | bold, separator()};
      if (productos.empty()) filas.push_back(text("No hay productos todavía"));
      for (const auto& p : productos) {
         filas.push_back(text(p.name + "  |  precio: " + std::to_string(p.price) +
                              "  |  cantidad: " + std::to_string(p.quanty)));
      }
      return vbox(filas);
   });

   auto aformulario = Container::Vertical({input_Buscar_Producto, botonBuscarProducto});

   auto pagina_buscar = Renderer(aformulario, [&] {
      Element resultado;

      if (productoEncontrado >= 0) {
         const Producto& p = productos[productoEncontrado];
         resultado = text("Nombre: " + p.name +
            " | precio: " + std::to_string(p.price) +
            " | cantidad: " + std::to_string(p.quanty));
      } else {
         resultado = text("ERROR: producto no encontrado");
      }

      return vbox({
         text("Buscar producto") | bold,
         separator(),
         text("Nombre del Producto:"), input_Buscar_Producto->Render() | border,
         botonBuscarProducto->Render() | center,
         resultado | color(exito_A ? Color::Green : Color::Red),
      });
   });

   auto pagina_salir = Renderer([] { return text("Presiona Enter para salir") | center; });

   auto paginas = Container::Tab({pagina_agregar, pagina_ver, pagina_buscar, pagina_salir}, &seleccion);
   auto principal = Container::Horizontal({menu, paginas});

   auto app = Renderer(principal, [&] {
      return hbox({
         menu->Render() | border | size(WIDTH, EQUAL, 25),
         paginas->Render() | border | flex,
      });
   });

   pantalla.Loop(app);
   return 0;
}