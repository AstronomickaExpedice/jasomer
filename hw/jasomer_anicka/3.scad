difference() {
    cube([56, 56, 20], center = true);
    translate([0, 0, -1.7])
    cube([56-1.7, 56-1.7, 20], center = true);
    translate([17, 8, 20/2-1])
       cylinder(h=1, d=17.55, 1);
    translate([17, 8, 20/2-2.7])
       cylinder(h=1, d=20, 1.7);
    translate([-28, -1, -3.5])
    cube([1.7, 10.7, 5]);
    
     translate([-25.6,-17.9-6.6,1])   
        translate([1.7/2, 1.7/2, -1])
        cube([30, 11.5, 10]);
    
     translate([21.48, -18.5,10-1.7])   
        cylinder(h=1.7, d=3.6, 1.7);
    
     #translate([-28+0.85+1.7/2, 28-1.7*2, 10-1.7])   
        cube([1, 2, 1.7]);
}

   translate([-25.6,-17.9-6.6,1])   
    difference() {
        cube([30+1.7, 11.5+1.7 ,7.3+1.7]);
        translate([1.7/2, 1.7/2, -1])
        cube([30, 11.5, 10]);
}