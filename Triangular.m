function [output] = Triangular(x,a,b,c)
    for i=1:length(x)
        if x(i) <= a && a ~= b
            x(i) = 0;
        elseif x(i) <= a && a == b
            x(i) = 1;
        elseif (a < x(i)) && (x(i) <= b)
            x(i) = (x(i)-a)/(b-a);
        elseif (b < x(i)) && (x(i) <= c)
            x(i) = (c-x(i))/(c-b);
        elseif c < x(i) 
            x(i) = 0;
        end
    end
    output = x;
end