# Her senaryo ayrı bir süreçte çalışır. Konsol, boru hattından gelen girdiyi ekrana yansıtmaz.
function(scenario id input)
    set(path "${CMAKE_CURRENT_BINARY_DIR}/${id}.in")
    file(WRITE "${path}" "${input}")
    execute_process(COMMAND "${APP}" INPUT_FILE "${path}" OUTPUT_VARIABLE screen
                    ERROR_VARIABLE errors RESULT_VARIABLE result TIMEOUT 10 ENCODING UTF-8)
    file(REMOVE "${path}")
    if(NOT "${result}" STREQUAL "0" OR errors)
        message(FATAL_ERROR "${id} failed: ${result} ${errors}")
    endif()
    foreach(fragment IN LISTS ARGN)
        string(FIND "${screen}" "${fragment}" found)
        if(found EQUAL -1)
            message(FATAL_ERROR "${id} missing [${fragment}] in [${screen}]")
        endif()
    endforeach()
    message(STATUS "${id} passed")
endfunction()

scenario(sample "7\n5\n202612345\n0\n" "Ayşe Yılmaz (202612345)" "80.0  (ham 90, 1 gün gecikme)"
         "Ortalama: 82.4   Harf: BB" "GANO: 3.00")
scenario(course "7\n6\nBILB2001\n0\n" "Ortalama: 74.8" "En yüksek: 94.0" "En düşük: 48.0")
scenario(invalid "abc\n7xyz\n7\n5\n0\n0\n" "Lütfen bir sayı girin" "Öğrenci bulunamadı")
scenario(entry "1\n123456789\nAda\nAk\n2\nA\nDers\n5\n3\n123456789\nA\n4\n123456789\nA\n1\nExam\n100\n92\n5\n123456789\n0\n"
         "Ada Ak" "Ortalama: 92.0" "GANO: 4.00")
scenario(interrupted "4\n123" "Ders kodu:")
scenario(rounding "1\n012345678\nAda\nAk\n2\nA\nAlpha\n3\n3\n012345678\nA\n4\n012345678\nA\n1\nExam\n100\n89.994\n5\n012345678\n0\n"
         "Ortalama: 89.99   Harf: BA")
