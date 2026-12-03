package com.arpan.usercrud.controller;

import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
public class VolatileDemoController {

    // pehle plain rakh ke bug dekha (stop pe worker latak sakta), ab volatile: har baar asli memory se padhe
    private volatile boolean running = true;

    @GetMapping("/volatile/start")
    public String start() {
        running = true;
        new Thread(() -> {
            while (running) {
                System.out.println("WORKER: loop shuru, running=" + running);
                long count = 0;
                while (running) {
                    count++;
                }
                System.out.println("WORKER: loop RUKA! count=" + count);
            }
        }).start();
        return "worker started (running=true)";
    }

    @GetMapping("/volatile/stop")
    public String stop() {
        running = false;
        System.out.println("MAIN: running=false set kar diya");
        return "stop signal bheja (running=false)";
    }
}
