clc;close;clear;

vel=10:5:40;
for ii=1:length(vel)
    V = vel(ii)*1609/3600; % convert mi/hr to m/s
    sim('half_car_ride_model.slx');
    xmax(ii)=max(xc(:,2));
end

plot(vel,xmax,'LineWidth',3);
xlabel('car speed (mi/hr)');ylabel('x_{max} (m)');
title('car max bouncing after going over a 25cmx30cm-bump ')