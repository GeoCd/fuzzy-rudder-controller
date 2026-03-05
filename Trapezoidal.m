function [output] = Trapezoidal(x,a,b,c,d)
    for i=1:length(x)
        if x(i) <= a && a ~= b
            x(i) = 0;
        elseif x(i) <= a && a == b
            x(i) = 1;
        elseif (a < x(i)) && (x(i) <= b)
            x(i) = (x(i)-a)/(b-a);
        elseif (b < x(i)) && (x(i) <= c)
            x(i) = 1;
        elseif (c < x(i)) && (x(i) <= d)
            x(i) = (d-x(i))/(d-c);
        elseif d < x(i) 
            x(i) = 0;
        end
    end
    output = x;
end