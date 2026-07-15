difference() {
    cylinder(h=39.9, d=75, center = true);
    translate([-65.5/2, -27.5/2, -15])
        cube([65.5, 27.5, 35]);
    translate([0, 0, -20])
    cylinder(h=5.1, d=20);
};
