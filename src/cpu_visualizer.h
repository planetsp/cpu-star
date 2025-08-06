#pragma once

#include <gtk/gtk.h>
#include <vector>
#include "cpu_monitor.h"
#include "task_manager.h"

class CPUVisualizer {
public:
    CPUVisualizer(GtkApplication* app, CPUMonitor* monitor, TaskManager* task_manager);
    ~CPUVisualizer();
    
    void show();
    void refresh();
    
private:
    GtkApplication* app_;
    GtkWidget* window_;
    GtkWidget* grid_;
    CPUMonitor* cpu_monitor_;
    TaskManager* task_manager_;
    std::vector<GtkWidget*> cpu_boxes_;
    
    void createWindow();
    void createCPUBoxes();
    void updateCPUBox(int core_id, double utilization);
    GdkRGBA getColorForUtilization(double utilization);
    
    // Event handlers
    static void onCPUBoxClicked(GtkGestureClick* gesture, int n_press, double x, double y, gpointer user_data);
    static void onStressTestClicked(GtkButton* button, gpointer user_data);
    static void onPinTaskClicked(GtkButton* button, gpointer user_data);
};
