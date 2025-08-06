#include "cpu_visualizer.h"
#include <iostream>
#include <sstream>
#include <cmath>

struct CPUBoxData {
    CPUVisualizer* visualizer;
    int core_id;
};

CPUVisualizer::CPUVisualizer(GtkApplication* app, CPUMonitor* monitor, TaskManager* task_manager)
    : app_(app), window_(nullptr), grid_(nullptr), cpu_monitor_(monitor), task_manager_(task_manager) {
    createWindow();
    createCPUBoxes();
}

CPUVisualizer::~CPUVisualizer() {
    // GTK will handle cleanup when the window is destroyed
}

void CPUVisualizer::show() {
    gtk_window_present(GTK_WINDOW(window_));
}

void CPUVisualizer::refresh() {
    const auto& cores = cpu_monitor_->getCores();
    for (size_t i = 0; i < cores.size() && i < cpu_boxes_.size(); ++i) {
        updateCPUBox(i, cores[i].utilization);
    }
}

void CPUVisualizer::createWindow() {
    window_ = gtk_application_window_new(app_);
    gtk_window_set_title(GTK_WINDOW(window_), "CPU-Star - CPU Monitor");
    gtk_window_set_default_size(GTK_WINDOW(window_), 800, 600);
    
    // Create main vertical box
    GtkWidget* main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(main_box, 10);
    gtk_widget_set_margin_end(main_box, 10);
    gtk_widget_set_margin_top(main_box, 10);
    gtk_widget_set_margin_bottom(main_box, 10);
    gtk_window_set_child(GTK_WINDOW(window_), main_box);
    
    // Create title label
    GtkWidget* title_label = gtk_label_new("CPU Core Utilization");
    gtk_widget_add_css_class(title_label, "title-1");
    gtk_box_append(GTK_BOX(main_box), title_label);
    
    // Create grid for CPU boxes
    grid_ = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid_), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid_), 5);
    gtk_widget_set_halign(grid_, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid_, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(main_box), grid_);
    
    // Create control buttons
    GtkWidget* button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_halign(button_box, GTK_ALIGN_CENTER);
    
    GtkWidget* stress_button = gtk_button_new_with_label("Start Stress Test");
    g_signal_connect(stress_button, "clicked", G_CALLBACK(onStressTestClicked), this);
    gtk_box_append(GTK_BOX(button_box), stress_button);
    
    GtkWidget* pin_button = gtk_button_new_with_label("Pin Task to CPU");
    g_signal_connect(pin_button, "clicked", G_CALLBACK(onPinTaskClicked), this);
    gtk_box_append(GTK_BOX(button_box), pin_button);
    
    gtk_box_append(GTK_BOX(main_box), button_box);
    
    // Create legend
    GtkWidget* legend_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    gtk_widget_set_halign(legend_box, GTK_ALIGN_CENTER);
    
    // Green legend
    GtkWidget* green_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget* green_color = gtk_label_new("■");
    gtk_widget_set_size_request(green_color, 20, 20);
    gtk_widget_add_css_class(green_color, "green-indicator");
    GtkWidget* green_label = gtk_label_new("Low (<70%)");
    gtk_box_append(GTK_BOX(green_box), green_color);
    gtk_box_append(GTK_BOX(green_box), green_label);
    gtk_box_append(GTK_BOX(legend_box), green_box);
    
    // Orange legend
    GtkWidget* orange_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget* orange_color = gtk_label_new("■");
    gtk_widget_set_size_request(orange_color, 20, 20);
    gtk_widget_add_css_class(orange_color, "orange-indicator");
    GtkWidget* orange_label = gtk_label_new("Medium (70-90%)");
    gtk_box_append(GTK_BOX(orange_box), orange_color);
    gtk_box_append(GTK_BOX(orange_box), orange_label);
    gtk_box_append(GTK_BOX(legend_box), orange_box);
    
    // Red legend
    GtkWidget* red_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget* red_color = gtk_label_new("■");
    gtk_widget_set_size_request(red_color, 20, 20);
    gtk_widget_add_css_class(red_color, "red-indicator");
    GtkWidget* red_label = gtk_label_new("High (>90%)");
    gtk_box_append(GTK_BOX(red_box), red_color);
    gtk_box_append(GTK_BOX(red_box), red_label);
    gtk_box_append(GTK_BOX(legend_box), red_box);
    
    gtk_box_append(GTK_BOX(main_box), legend_box);
}

void CPUVisualizer::createCPUBoxes() {
    int core_count = cpu_monitor_->getCoreCount();
    cpu_boxes_.clear();
    
    // Calculate grid dimensions (try to make it roughly square)
    int cols = (int)std::ceil(std::sqrt(core_count));
    
    for (int i = 0; i < core_count; ++i) {
        // Create frame for CPU core
        GtkWidget* frame = gtk_frame_new(nullptr);
        gtk_widget_set_size_request(frame, 120, 80);
        
        // Create vertical box for core info
        GtkWidget* core_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_halign(core_box, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(core_box, GTK_ALIGN_CENTER);
        
        // Core label
        std::ostringstream oss;
        oss << "Core " << i;
        GtkWidget* core_label = gtk_label_new(oss.str().c_str());
        gtk_widget_add_css_class(core_label, "heading");
        
        // Utilization label
        GtkWidget* util_label = gtk_label_new("0.0%");
        gtk_widget_add_css_class(util_label, "caption");
        
        gtk_box_append(GTK_BOX(core_box), core_label);
        gtk_box_append(GTK_BOX(core_box), util_label);
        gtk_frame_set_child(GTK_FRAME(frame), core_box);
        
        // Add click gesture
        GtkGesture* click_gesture = gtk_gesture_click_new();
        CPUBoxData* box_data = new CPUBoxData{this, i};
        g_signal_connect(click_gesture, "pressed", G_CALLBACK(onCPUBoxClicked), box_data);
        gtk_widget_add_controller(frame, GTK_EVENT_CONTROLLER(click_gesture));
        
        // Position in grid
        int row = i / cols;
        int col = i % cols;
        gtk_grid_attach(GTK_GRID(grid_), frame, col, row, 1, 1);
        
        cpu_boxes_.push_back(frame);
    }
}

void CPUVisualizer::updateCPUBox(int core_id, double utilization) {
    if (core_id >= (int)cpu_boxes_.size()) return;
    
    GtkWidget* frame = cpu_boxes_[core_id];
    GtkWidget* core_box = gtk_frame_get_child(GTK_FRAME(frame));
    
    // Get the utilization label (second child)
    GtkWidget* first_child = gtk_widget_get_first_child(core_box);
    GtkWidget* util_label = gtk_widget_get_next_sibling(first_child);
    
    // Update text
    std::ostringstream oss;
    oss.precision(1);
    oss << std::fixed << utilization << "%";
    gtk_label_set_text(GTK_LABEL(util_label), oss.str().c_str());
    
    // Update background color
    GdkRGBA color = getColorForUtilization(utilization);
    
    // Apply CSS for background color
    GtkCssProvider* provider = gtk_css_provider_new();
    std::ostringstream css;
    css << "frame { background-color: rgba(" 
        << (int)(color.red * 255) << "," 
        << (int)(color.green * 255) << "," 
        << (int)(color.blue * 255) << "," 
        << color.alpha << "); }";
    
    gtk_css_provider_load_from_string(provider, css.str().c_str());
    gtk_widget_add_css_class(frame, "cpu-core");
    
    GtkStyleContext* context = gtk_widget_get_style_context(frame);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider),
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

GdkRGBA CPUVisualizer::getColorForUtilization(double utilization) {
    GdkRGBA color;
    color.alpha = 0.7;
    
    if (utilization > 90.0) {
        // Red for high utilization
        color.red = 0.9;
        color.green = 0.1;
        color.blue = 0.1;
    } else if (utilization > 70.0) {
        // Orange for medium utilization
        color.red = 1.0;
        color.green = 0.6;
        color.blue = 0.0;
    } else {
        // Green for low utilization
        color.red = 0.0;
        color.green = 0.8;
        color.blue = 0.0;
    }
    
    return color;
}

void CPUVisualizer::onCPUBoxClicked(GtkGestureClick* gesture, int n_press, double x, double y, gpointer user_data) {
    CPUBoxData* data = (CPUBoxData*)user_data;
    std::cout << "Clicked on CPU Core " << data->core_id << std::endl;
    
    // Here you could show a context menu or dialog for core-specific actions
}

void CPUVisualizer::onStressTestClicked(GtkButton* button, gpointer user_data) {
    CPUVisualizer* visualizer = (CPUVisualizer*)user_data;
    std::cout << "Starting stress test..." << std::endl;
    
    // Start a background stress test
    visualizer->task_manager_->startStressTest();
}

void CPUVisualizer::onPinTaskClicked(GtkButton* button, gpointer user_data) {
    CPUVisualizer* visualizer = (CPUVisualizer*)user_data;
    std::cout << "Pin task dialog..." << std::endl;
    
    // Here you could show a dialog to select a process and CPU core
    visualizer->task_manager_->showPinTaskDialog();
}
