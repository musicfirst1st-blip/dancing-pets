import { useState } from 'react';
import dogSvg from '../assets/images/dog.svg';
import '../styles/animations.css';

function DancingDog() {
  const [isPlaying, setIsPlaying] = useState(true);

  const toggleAnimation = () => {
    setIsPlaying(!isPlaying);
  };

  return (
    <div className="dancing-dog-container">
      <h1 className="title">댄싱 강아지 🐕</h1>

      <div className={`dog-wrapper ${isPlaying ? 'dancing' : 'paused'}`}>
        <img
          src={dogSvg}
          alt="Dancing Dog"
          className="dog-image"
        />
      </div>

      <button
        className="control-button"
        onClick={toggleAnimation}
      >
        {isPlaying ? '⏸️ 일시정지' : '▶️ 춤추기'}
      </button>

      <p className="description">
        귀여운 강아지가 꼬리를 흔들며 춤을 춥니다! 💃
      </p>
    </div>
  );
}

export default DancingDog;
