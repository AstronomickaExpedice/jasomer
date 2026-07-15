difference() {
    union() {
        cylinder(h=65, d=75, center = true);
        translate([0, 0, -65/2])
            cylinder(h=20, d= 79);    
    }
        translate([0, 0, -65/2])
            cylinder(h=10, d=30, center = true);
    translate([0, 0, 2.5])    
        cylinder(h=65, d=70, center = true);
    };
