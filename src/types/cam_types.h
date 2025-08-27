struct cameraIntrinsics{
    unsigned int image_width;
    unsigned int image_height;
    float principle_axis_x;
    float principle_axis_y;
    float focal_length_x;
    float flocal_length_y;
    float aspect_ratio;

    float distortion_coeff_k1;
    float distortion_coeff_k2;
    float distortion_coeff_k3;
    float distortion_coeff_k4;
    float distortion_coeff_k5;
    float distortion_coeff_k6;

    float inv_distortion_coeff_k1;
    float inv_distortion_coeff_k2;
    float inv_distortion_coeff_k3;
    float inv_distortion_coeff_k4;
    float inv_distortion_coeff_k5;
    float inv_distortion_coeff_k6;
    float inv_distortion_coeff_k7;

    float inv_scale;
    float radial_fov;
    float mirror_xi;
    
};

struct cameraExtrinsics{
    float pos_x;
    float pos_y;
    float pos_z;
    
    float rot_yaw;
    float rot_pitch;
    float rot_roll;
};
