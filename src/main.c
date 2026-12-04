#include <gtk/gtk.h>

static void fill_directory(GtkTreeStore* store, const char* path, GtkTreeIter* parent) {
    GError* error = NULL;
    GDir* dir = g_dir_open(path, 0, &error);
    
    if (dir == NULL) {
        g_printerr("%s\n", error->message);
        g_error_free(error);
        return;
    }

    const char* name;

    while ((name = g_dir_read_name(dir)) != NULL) {
        GtkTreeIter row;
        gtk_tree_store_append(store, &row, parent);
        
        char* display_name = g_filename_display_name(name);
        gtk_tree_store_set(store, &row, 0, display_name, -1);
        g_free(display_name);
        
        char* child_path = g_build_filename(path, name, NULL);

        if (!g_file_test(child_path, G_FILE_TEST_IS_SYMLINK) &&
            g_file_test(child_path, G_FILE_TEST_IS_DIR)) {
            fill_directory(store, child_path, &row);
        }
        
        g_free(child_path);   
        
    }
    
    g_dir_close(dir);
}

static void on_activate(GtkApplication* app, gpointer user_data) {
    (void)user_data;
    
    GtkWidget* window = gtk_application_window_new(app);
    
    GtkTreeStore* store = gtk_tree_store_new(1, G_TYPE_STRING);

    fill_directory(store, ".", NULL); 

    GtkWidget* tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);

    GtkCellRenderer* renderer = gtk_cell_renderer_text_new();
    GtkTreeViewColumn* column = gtk_tree_view_column_new_with_attributes(
        "Name", renderer, "text", 0, NULL
    );
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), column);
    
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), tree);
    gtk_window_set_child(GTK_WINDOW(window), scroll);
    gtk_window_set_default_size(GTK_WINDOW(window), 640, 480);
 
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char** argv) {
    GtkApplication *app = gtk_application_new(
        "org.example.FileViewer", G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    
    return status;
}
