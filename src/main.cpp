#include <gtk/gtk.h>
#include <thread>
#include <chrono>
#include "cpu_monitor.h"
#include "cpu_visualizer.h"
#include "task_manager.h"

static CPUMonitor* cpu_monitor = nullptr;
static CPUVisualizer* cpu_visualizer = nullptr;
static TaskManager* task_manager = nullptr;

// Update callback for refreshing CPU data
static gboolean update_cpu_data(gpointer user_data) {
    if (cpu_monitor && cpu_visualizer) {
        cpu_monitor->update();
        cpu_visualizer->refresh();
    }
    return G_SOURCE_CONTINUE; // Keep the timer running
}

static void activate(GtkApplication* app, gpointer user_data) {
    // Initialize components
    cpu_monitor = new CPUMonitor();
    task_manager = new TaskManager();
    cpu_visualizer = new CPUVisualizer(app, cpu_monitor, task_manager);
    
    // Initial update
    cpu_monitor->update();
    
    // Set up timer for periodic updates (1000ms = 1 second)
    g_timeout_add(1000, update_cpu_data, nullptr);
    
    // Show the main window
    cpu_visualizer->show();
}

static void cleanup(GtkApplication* app, gpointer user_data) {
    delete cpu_visualizer;
    delete cpu_monitor;
    delete task_manager;
}

int main(int argc, char** argv) {
    GtkApplication* app = gtk_application_new("com.example.cpu-star", G_APPLICATION_DEFAULT_FLAGS);
    
    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);
    g_signal_connect(app, "shutdown", G_CALLBACK(cleanup), nullptr);
    
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    
    g_object_unref(app);
    return status;
}
