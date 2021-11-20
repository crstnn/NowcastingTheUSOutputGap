function ret = test_func(v1, v2)
    
    %retVal = 0;
    
    for i = 1:length(v1) 
        v1(i) = v1(i) + v2; 
    end 
    
    %for i = 1:length(v1) 
    %    retVal = v1(i) + v2; 
    %end 
    
    ret = v1;
end

