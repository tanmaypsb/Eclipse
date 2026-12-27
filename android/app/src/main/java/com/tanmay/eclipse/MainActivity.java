package com.tanmay.eclipse;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.widget.TextView;

import com.tanmay.eclipse.databinding.ActivityMainBinding;

public class MainActivity extends AppCompatActivity {

    // Used to load the 'eclipse' library on application startup.
    static {
        System.loadLibrary("eclipse");
    }

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());

        // Example of a call to a native method
        TextView tv = binding.sampleText;
        tv.setText(stringFromJNI());
    }

    /**
     * A native method that is implemented by the 'eclipse' native library,
     * which is packaged with this application.
     */
    public native String stringFromJNI();
}