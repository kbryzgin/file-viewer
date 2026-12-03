#include <gtk/gtk.h>

static void on_activate(GtkApplication* app, gpointer user_data) {
    (void)user_data;
    
    GtkWidget* window = gtk_application_window_new(app);
    
    GtkTreeStore* store = gtk_tree_store_new(1, G_TYPE_STRING);
    GtkTreeIter folder;
    GtkTreeIter file;

    gtk_tree_store_append(store, &folder, NULL);
    gtk_tree_store_set(store, &folder, 0, "docs", -1);
    
    gtk_tree_store_append(store, &file, &folder);
    gtk_tree_store_set(store, &file, 0, "notes.txt", -1);    

    GtkWidget* tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);

    GtkCellRenderer* renderer = gtk_cell_renderer_text_new();
    GtkTreeViewColumn* column = gtk_tree_view_column_new_with_attributes(
        "Name", renderer, "text", 0, NULL
    );
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), column);
    
    gtk_window_set_child(GTK_WINDOW(window), tree);
    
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
