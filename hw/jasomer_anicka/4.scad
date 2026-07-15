difference(){
    cube([56-1.7, 56-1.7, 10], center = true);
    translate([0, 0, 1.7])
    cube([56-1.7*2, 56-1.7*2, 10], center = true);
}
difference(){
    translate([0, 0, -1-1.7])
    cube([56, 56, 5], center = true);
    translate([0, 0, 1.7])
    cube([56-1.7*2, 56-1.7*2, 10], center = true);
}