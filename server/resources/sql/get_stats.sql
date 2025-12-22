SELECT category, COUNT(*) as count 
FROM regulatory_acts 
GROUP BY category;